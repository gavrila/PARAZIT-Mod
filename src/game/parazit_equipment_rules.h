#pragma once

constexpr bool ParazitHasOptionalEntityCapacity(int available) {
    return available > 8;
}

constexpr int ParazitAlarmRadius(int configured) {
    return configured < 48 ? 48 : configured > 160 ? 160 : configured;
}

constexpr int ParazitAlarmLifetime(int configured) {
    return configured < 5 ? 5 : configured > 120 ? 120 : configured;
}
