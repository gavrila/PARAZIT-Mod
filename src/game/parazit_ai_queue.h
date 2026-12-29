// Copyright PARAZIT-Mod. Optional local inference worker, independent of game syscalls.
// Not wired to the game yet: native transport and lifecycle integration follow
// real-runtime validation. Both the caller and backend must respect cancellation.
#ifndef PARAZIT_AI_QUEUE_H
#define PARAZIT_AI_QUEUE_H

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace parazit {
namespace ai {

using Clock = std::chrono::steady_clock;
constexpr std::size_t QueueLimit = 8; // queued, in-flight and undelivered results
constexpr std::size_t PromptLimit = 768;
constexpr std::size_t ResponseLimit = 120;

enum class Priority { Ambient, PlayerQuestion };
enum class State { Ok, Failed, Expired, Cancelled, UnsafeOutput };
enum class Admission { Accepted, Full, Duplicate, Invalid, Stopped };

struct Identity {
    std::uint64_t map = 0;
    int slot = -1;
    std::uint64_t connection = 0;
    bool operator==(const Identity& other) const {
        return map == other.map && slot == other.slot && connection == other.connection;
    }
};

struct Request {
    Identity recipient;
    Priority priority = Priority::Ambient;
    std::string prompt;
    int maxTokens = 24;
    std::chrono::milliseconds ttl{15000};
    bool selectionOnly = false;
};

struct Response {
    std::uint64_t id = 0;
    Identity recipient;
    State state = State::Failed;
    std::string text;
    Clock::time_point deadline{};
    bool selectionOnly = false;
};

inline bool CanDeliver(const Response& response, const Identity& current,
                       Clock::time_point now = Clock::now()) {
    return response.state == State::Ok && response.recipient == current && now < response.deadline;
}

// Supported accented Latin letters that are transliterated to ASCII for game chat.
inline constexpr std::pair<const char*, char> Utf8AsciiMap[] = {
    {u8"\u0103",'a'},{u8"\u00e2",'a'},{u8"\u00ee",'i'},{u8"\u0219",'s'},{u8"\u015f",'s'},{u8"\u021b",'t'},{u8"\u0163",'t'},
    {u8"\u0102",'A'},{u8"\u00c2",'A'},{u8"\u00ce",'I'},{u8"\u0218",'S'},{u8"\u015e",'S'},{u8"\u021a",'T'},{u8"\u0162",'T'},
    {u8"\u00e1",'a'},{u8"\u00e9",'e'},{u8"\u00ed",'i'},{u8"\u00f3",'o'},{u8"\u00f6",'o'},{u8"\u0151",'o'},{u8"\u00fa",'u'},{u8"\u00fc",'u'},{u8"\u0171",'u'},
    {u8"\u00c1",'A'},{u8"\u00c9",'E'},{u8"\u00cd",'I'},{u8"\u00d3",'O'},{u8"\u00d6",'O'},{u8"\u0150",'O'},{u8"\u00da",'U'},{u8"\u00dc",'U'},{u8"\u0170",'U'},
    {u8"\u0105",'a'},{u8"\u0107",'c'},{u8"\u0119",'e'},{u8"\u0142",'l'},{u8"\u0144",'n'},{u8"\u015b",'s'},{u8"\u017a",'z'},{u8"\u017c",'z'},
    {u8"\u0104",'A'},{u8"\u0106",'C'},{u8"\u0118",'E'},{u8"\u0141",'L'},{u8"\u0143",'N'},{u8"\u015a",'S'},{u8"\u0179",'Z'},{u8"\u017b",'Z'},
};

// Only ASCII display text reaches the game. Map the supported languages'
// accented letters; reject unsupported UTF-8/control bytes, command delimiters,
// potentially active color/shortcut syntax, double quotes and backslashes.
// Return empty on invalid or oversized output instead of truncating a message.
inline std::string DisplayText(const std::string& raw) {
    if (raw.empty() || raw.size() > ResponseLimit * 3) return {};
    std::string out;
    for (std::size_t i = 0; i < raw.size();) {
        const auto c = static_cast<unsigned char>(raw[i]);
        if (c >= 128) {
            bool found = false;
            for (const auto& pair : Utf8AsciiMap) {
                if (raw.compare(i, 2, pair.first) == 0) {
                    out += pair.second;
                    i += 2;
                    found = true;
                    break;
                }
            }
            if (!found) return {};
        } else {
            // Preserve safe ET color codes (^0-^7) in game chat output.
            if (c == '^' && i + 1 < raw.size() && raw[i + 1] >= '0' && raw[i + 1] <= '7') {
                out += static_cast<char>(c);
                out += raw[i + 1];
                i += 2;
                continue;
            }
            const bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
            const bool digit = c >= '0' && c <= '9';
            if (!letter && !digit && c != ' ' && c != '.' && c != ',' && c != '?' &&
                c != '!' && c != '\'' && c != '-' && c != ':' && c != '(' && c != ')' &&
                c != '+' && c != '*' && c != '/' && c != '=' && c != '%' && c != '<' &&
                c != '>' && c != '_' && c != '#' && c != '&' && c != '|') return {};
            if (c != ' ' || (!out.empty() && out.back() != ' ')) out += static_cast<char>(c);
            ++i;
        }
        if (out.size() > ResponseLimit) return {};
    }
    if (!out.empty() && out.back() == ' ') out.pop_back();
    if (out.empty() || out.front() == '!' || out.front() == ':' || out.front() == '.') return {};
    return out;
}

// Remove common model formatting noise before strict display validation:
// reasoning blocks, Markdown emphasis/headings/fences, JSON braces and
// brackets, backticks. DisplayText then rejects any remaining unsafe syntax.
inline std::string CleanModelText(std::string raw) {
    auto stripTag = [&](const std::string& open, const std::string& close) {
        for (;;) {
            const auto a = raw.find(open);
            if (a == std::string::npos) break;
            const auto b = raw.find(close, a + open.size());
            if (b == std::string::npos) { raw.erase(a, open.size()); break; }
            raw.erase(a, b + close.size() - a);
        }
    };
    stripTag("<think>", "</think>");
    stripTag("<thinking>", "</thinking>");
    stripTag("<reasoning>", "</reasoning>");
    std::string out;
    out.reserve(raw.size());
    bool space = false;
    for (std::size_t i = 0; i < raw.size();) {
        const auto c = static_cast<unsigned char>(raw[i]);
        if (c >= 128) {
            // Keep supported accented letters for DisplayText to transliterate;
            // drop unsupported UTF-8 code points (emoji, smart punctuation and
            // other symbols) instead of rejecting the whole reply.
            if (i + 1 < raw.size()) {
                bool supported = false;
                for (const auto& pair : Utf8AsciiMap) {
                    if (raw.compare(i, 2, pair.first) == 0) {
                        if (space) { out += ' '; space = false; }
                        out.append(raw, i, 2);
                        i += 2;
                        supported = true;
                        break;
                    }
                }
                if (supported) {
                    if (out.size() > ResponseLimit * 3) return {};
                    continue;
                }
            }
            std::size_t n = 1;
            if ((c & 0xE0) == 0xC0) n = 2;
            else if ((c & 0xF0) == 0xE0) n = 3;
            else if ((c & 0xF8) == 0xF0) n = 4;
            if (i + n > raw.size()) n = raw.size() - i;
            bool valid = n > 1;
            for (std::size_t k = 1; valid && k < n; ++k)
                if ((static_cast<unsigned char>(raw[i + k]) & 0xC0) != 0x80) valid = false;
            i += valid ? n : 1;
            space = !out.empty();
            continue;
        }
        if (c == '\r' || c == '\n' || c == '\t' || c == ' ') { space = !out.empty(); ++i; continue; }
        // Drop Markdown/JSON/code punctuation that is never useful in game chat.
        if (c == '*' || c == '#' || c == '`' || c == '_' || c == '{' || c == '}' ||
            c == '[' || c == ']' || c == '"' || c == '\\' || c == '|' || c == '~') { space = !out.empty(); ++i; continue; }
        if (space) { out += ' '; space = false; }
        out += static_cast<char>(c);
        if (out.size() > ResponseLimit * 3) return {};
        ++i;
    }
    if (!out.empty() && out.back() == ' ') out.pop_back();
    // Token-capped replies arrive with finish_reason "length"; keep the useful
    // prefix at a word boundary instead of rejecting the whole answer.
    if (out.size() > ResponseLimit) {
        std::size_t cut = out.rfind(' ', ResponseLimit);
        if (cut == std::string::npos || cut < ResponseLimit / 3) cut = ResponseLimit;
        out.resize(cut);
        while (!out.empty() && (out.back() == ' ' || out.back() == ',' || out.back() == ';' || out.back() == '-')) out.pop_back();
    }
    if (!out.empty() && out.back() == ' ') out.pop_back();
    return out;
}

// Transport returns plain content only. It receives the absolute monotonic
// deadline and cancellation token. Implementations must never access game
// state and must promptly return when cancelled; no detached work is allowed.
using Transport = std::function<bool(const Request&, Clock::time_point,
                                     const std::atomic<bool>&, std::string&)>;

class Queue {
public:
    explicit Queue(Transport transport) : transport_(std::move(transport)),
        worker_([this] { run(); }) {}
    ~Queue() { stop(); }
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    Admission submit(Request request, std::uint64_t& id) {
        id = 0;
        if (request.recipient.map == 0 || request.recipient.slot < 0 ||
            request.recipient.slot >= 64 || request.recipient.connection == 0 ||
            request.prompt.empty() || request.prompt.size() > PromptLimit ||
            request.prompt.find('\0') != std::string::npos ||
            request.maxTokens < 1 || request.maxTokens > 60 ||
            request.ttl.count() < 1 || request.ttl.count() > 30000) return Admission::Invalid;
        std::lock_guard<std::mutex> lock(mutex_);
        if (stopping_) return Admission::Stopped;
        auto duplicates = [&](const Pending& p) {
            return p.request.recipient == request.recipient && p.request.prompt == request.prompt;
        };
        if ((active_ && duplicates(activeRequest_)) ||
            std::any_of(pending_.begin(), pending_.end(), duplicates)) return Admission::Duplicate;
        // Reserve two slots for human questions even when ambient chat is busy.
        const std::size_t used = pending_.size() + results_.size() + (active_ ? 1 : 0);
        const std::size_t limit = request.priority == Priority::Ambient ? QueueLimit - 2 : QueueLimit;
        if (used >= limit) return Admission::Full;
        Pending next;
        next.id = nextId_++;
        next.deadline = Clock::now() + request.ttl;
        next.request = std::move(request);
        id = next.id;
        // Human questions are FIFO ahead of ambient prompts, but do not
        // preempt a partially generated request (keeps one backend slot).
        auto position = pending_.end();
        if (next.request.priority == Priority::PlayerQuestion)
            position = std::find_if(pending_.begin(), pending_.end(), [](const Pending& p) {
                return p.request.priority == Priority::Ambient;
            });
        pending_.insert(position, std::move(next));
        changed_.notify_one();
        return Admission::Accepted;
    }

    std::vector<Response> poll() {
        std::lock_guard<std::mutex> lock(mutex_);
        std::vector<Response> result;
        result.swap(results_);
        return result;
    }

    // Lightweight adaptive load signal for the game thread: true while the
    // single worker is generating or another request is waiting. Ambient chat
    // is skipped under load so player questions keep priority.
    bool Busy() {
        std::lock_guard<std::mutex> lock(mutex_);
        return active_ || !pending_.empty();
    }
    std::size_t Depth() {
        std::lock_guard<std::mutex> lock(mutex_);
        return pending_.size() + (active_ ? 1 : 0) + results_.size();
    }

    void stop() {
        std::lock_guard<std::mutex> stopLock(stopMutex_);
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stopping_ = true;
            cancelled_.store(true);
            pending_.clear();
            results_.clear();
            changed_.notify_all();
        }
        if (worker_.joinable()) worker_.join();
    }

private:
    struct Pending {
        std::uint64_t id = 0;
        Clock::time_point deadline{};
        Request request;
    };

    void run() {
        while (true) {
            Pending item;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                changed_.wait(lock, [this] { return stopping_ || !pending_.empty(); });
                if (stopping_) return;
                item = std::move(pending_.front());
                pending_.pop_front();
                active_ = true;
                activeRequest_ = item;
            }
            Response response{item.id, item.request.recipient, State::Failed, {}, item.deadline, item.request.selectionOnly};
            if (Clock::now() >= item.deadline) {
                response.state = State::Expired;
            } else {
                std::string raw;
                bool success = false;
                try {
                    success = transport_ && transport_(item.request, item.deadline, cancelled_, raw);
                } catch (...) {
                    success = false;
                }
                if (cancelled_.load()) response.state = State::Cancelled;
                else if (Clock::now() >= item.deadline) response.state = State::Expired;
                else if (success) {
                    response.text = DisplayText(CleanModelText(raw));
                    response.state = response.text.empty() ? State::UnsafeOutput : State::Ok;
                }
            }
            std::lock_guard<std::mutex> lock(mutex_);
            active_ = false;
            activeRequest_ = Pending{};
            if (stopping_) return;
            results_.push_back(std::move(response));
        }
    }

    Transport transport_;
    std::mutex mutex_;
    std::mutex stopMutex_;
    std::condition_variable changed_;
    std::deque<Pending> pending_;
    std::vector<Response> results_;
    Pending activeRequest_;
    std::uint64_t nextId_ = 1;
    bool active_ = false;
    bool stopping_ = false;
    std::atomic<bool> cancelled_{false};
    std::thread worker_; // Last member: all worker-visible state is initialized.
};

} // namespace ai
} // namespace parazit
#endif
