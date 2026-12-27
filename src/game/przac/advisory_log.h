#pragma once

// The worker owns only immutable physical filenames and formatted log lines.
// No engine syscalls, player pointers, SQLite handles or policy state cross threads.
#include <atomic>
#include <condition_variable>
#include <deque>
#include <fstream>
#include <mutex>
#include <string>
#if defined(_WIN32)
#include <thread>
#elif !defined(__EMSCRIPTEN__)
#include <pthread.h>
#endif
#include <utility>
#include <cstddef>

namespace przac {
class AdvisoryLog {
public:
    using Writer = bool (*)(const std::string&, const std::string&);
private:
    struct Entry { std::string path, line; };
    static constexpr std::size_t Capacity = 256;
    std::atomic<unsigned> failures{0};
#if !defined(__EMSCRIPTEN__)
    std::mutex mutex;
    std::condition_variable cv;
    std::deque<Entry> queue;
#if defined(_WIN32)
    std::thread worker;
    bool running() const { return worker.joinable(); }
#else
    pthread_t worker{};
    bool workerStarted = false;
    bool running() const { return workerStarted; }
    static void* threadEntry(void* context) {
        static_cast<AdvisoryLog*>(context)->run();
        return nullptr;
    }
#endif
    bool stopping = false;
    bool writing = false;

    void run() {
        std::unique_lock<std::mutex> lock(mutex);
        for (;;) {
            cv.wait(lock, [&] { return stopping || !queue.empty(); });
            if (queue.empty() && stopping) break;
            std::deque<Entry> batch;
            batch.swap(queue);
            writing = true;
            lock.unlock();
            // Coalesce adjacent records for the same path while retaining order.
            for (std::size_t i = 0; i < batch.size();) {
                std::string payload = std::move(batch[i].line);
                const std::string& path = batch[i].path;
                ++i;
                while (i < batch.size() && batch[i].path == path)
                    payload += batch[i++].line;
                if (!writer(path, payload)) ++failures;
            }
            lock.lock();
            writing = false;
            cv.notify_all();
        }
    }
#endif
    static bool write(const std::string& path, const std::string& line) {
        std::ofstream file(path.c_str(), std::ios::out | std::ios::app | std::ios::binary);
        if (!file) return false;
        file << line;
        file.flush();
        return file.good();
    }
    // An optional sink may rotate ordinary event files. It must own only
    // filesystem data, be thread-safe and never access engine or DB state.
    const Writer writer;
public:
    explicit AdvisoryLog(Writer sink = &write) : writer(sink) {}
    AdvisoryLog(const AdvisoryLog&) = delete;
    AdvisoryLog& operator=(const AdvisoryLog&) = delete;
    ~AdvisoryLog() { stop(); }

    // Single main-thread producer. Start only at map initialization, never
    // during a report. A failed native startup falls back to synchronous I/O.
    void start() {
#if !defined(__EMSCRIPTEN__)
        if (running()) return;
        stopping = false;
#if defined(_WIN32)
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
        try { worker = std::thread(&AdvisoryLog::run, this); }
        catch (...) { /* Synchronous fallback. */ }
#else
        worker = std::thread(&AdvisoryLog::run, this);
#endif
#else
        workerStarted = pthread_create(&worker, nullptr, &AdvisoryLog::threadEntry, this) == 0;
#endif
#endif
    }

    bool append(std::string path, std::string line) {
#if !defined(__EMSCRIPTEN__)
        if (running()) {
            {
                std::lock_guard<std::mutex> lock(mutex);
                if (queue.size() < Capacity) {
                    queue.push_back({std::move(path), std::move(line)});
                    cv.notify_one();
                    return true;
                }
            }
            // Backpressure, not dropping evidence. Rare overload can block.
            drain();
        }
#endif
        return writer(path, line);
    }

    void drain() {
#if !defined(__EMSCRIPTEN__)
        if (!running()) return;
        std::unique_lock<std::mutex> lock(mutex);
        cv.wait(lock, [&] { return queue.empty() && !writing; });
#endif
    }

    void stop() {
#if !defined(__EMSCRIPTEN__)
        if (!running()) return;
        {
            std::lock_guard<std::mutex> lock(mutex);
            stopping = true;
        }
        cv.notify_one();
#if defined(_WIN32)
        worker.join();
#else
        pthread_join(worker, nullptr);
        workerStarted = false;
#endif
#endif
    }

    unsigned takeFailures() { return failures.exchange(0); }
};
} // namespace przac
