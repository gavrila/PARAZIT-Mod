// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
// Bounds and address handling for the legacy local GeoIP Country database.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace parazit::geoip {
constexpr unsigned unknown = 255;
constexpr unsigned local = 254;
constexpr unsigned maxCountry = 253;
constexpr std::uint32_t countryBegin = 16776960u;
constexpr std::size_t nodeSize = 6;
constexpr std::size_t maxDatabaseBytes = countryBegin * nodeSize;

inline bool port(std::string_view s) {
    if (s.empty() || s.size() > 5) return false;
    unsigned n = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
        n = n * 10u + static_cast<unsigned>(c - '0');
    }
    return n <= 65535u;
}

inline bool parseIPv4(std::string_view s, std::uint32_t& result) {
    std::uint32_t ip = 0;
    for (int i = 0; i < 4; ++i) {
        unsigned n = 0, digits = 0;
        while (!s.empty() && s.front() >= '0' && s.front() <= '9') {
            if (++digits > 3) return false;
            n = n * 10u + static_cast<unsigned>(s.front() - '0');
            s.remove_prefix(1);
        }
        if (!digits || n > 255u) return false;
        ip = (ip << 8u) | n;
        if (i != 3) {
            if (s.empty() || s.front() != '.') return false;
            s.remove_prefix(1);
        }
    }
    if (!s.empty()) return false;
    result = ip;
    return true;
}

// Strip only a validated endpoint port. Never split bare IPv6 at its first colon.
inline std::string_view host(std::string_view s) {
    if (!s.empty() && s.front() == '[') {
        const auto close = s.find(']');
        if (close == std::string_view::npos || close <= 1) return s;
        const auto inner = s.substr(1, close - 1);
        const auto tail = s.substr(close + 1);
        if (inner.find(':') != std::string_view::npos &&
            (tail.empty() || (tail.front() == ':' && port(tail.substr(1)))))
            return inner;
        return s;
    }
    const auto colon = s.find(':');
    if (colon == std::string_view::npos || s.find(':', colon + 1) != std::string_view::npos)
        return s;
    const auto head = s.substr(0, colon);
    std::uint32_t unused = 0;
    if ((parseIPv4(head, unused) || head == "localhost") && port(s.substr(colon + 1)))
        return head;
    return s;
}

inline bool ipv4(std::string_view s, std::uint32_t& ip) {
    s = host(s);
    constexpr std::string_view mapped = "::ffff:";
    constexpr std::string_view mappedUpper = "::FFFF:";
    if (s.substr(0, mapped.size()) == mapped || s.substr(0, mappedUpper.size()) == mappedUpper)
        s.remove_prefix(mapped.size());
    return parseIPv4(s, ip);
}

inline bool loopback(std::string_view address, std::uint32_t ip) {
    address = host(address);
    return (ip >> 24u) == 127u || address == "localhost" ||
        address == "::1" || address == "0:0:0:0:0:0:0:1";
}

inline bool privateNetwork(std::uint32_t ip) {
    const auto first = ip >> 24u;
    const auto second = (ip >> 16u) & 255u;
    return first == 10u || (first == 172u && second >= 16u && second <= 31u) ||
        (first == 192u && second == 168u) || (first == 169u && second == 254u);
}

inline bool canLookup(std::uint32_t ip) {
    const auto first = ip >> 24u;
    const auto second = (ip >> 16u) & 255u;
    return first != 0u && first != 127u && first < 224u &&
        !(first == 100u && second >= 64u && second <= 127u) && !privateNetwork(ip);
}

inline bool validSize(std::size_t size) {
    // At most the representable number of internal 24-bit trie nodes.
    return size >= nodeSize && size <= maxDatabaseBytes;
}

inline unsigned lookup(const unsigned char* bytes, std::size_t size, std::uint32_t ip) {
    if (!bytes || !validSize(size) || !canLookup(ip)) return unknown;
    std::uint32_t node = 0;
    std::uint32_t visited[32]{};
    unsigned depth = 0;
    for (int bit = 31; bit >= 0; --bit) {
        for (unsigned i = 0; i < depth; ++i)
            if (visited[i] == node) return unknown;
        visited[depth++] = node;
        const auto offset = static_cast<std::size_t>(node) * nodeSize;
        if (offset > size - nodeSize) return unknown;
        const auto* p = bytes + offset + (((ip >> bit) & 1u) ? 3u : 0u);
        node = std::uint32_t(p[0]) | (std::uint32_t(p[1]) << 8u) |
            (std::uint32_t(p[2]) << 16u);
        if (node >= countryBegin) {
            const unsigned id = node - countryBegin;
            return id > 0u && id <= maxCountry ? id : unknown;
        }
    }
    return unknown;
}
} // namespace parazit::geoip
