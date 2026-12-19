#ifndef PARAZIT_OBJECTIVE_RULES_H
#define PARAZIT_OBJECTIVE_RULES_H

// Stock ET map scripts advertise at most eight numbered objectives.
enum class ParazitObjectiveState { Unknown, Open, Complete, Failed };

inline int ParazitObjectiveCount(const char* value, int maxCount) {
    if (!value || value[0] < '1' || value[0] > '8' || value[1]) return 0;
    const int count = value[0] - '0';
    return count <= maxCount ? count : 0;
}

inline ParazitObjectiveState ParazitParseObjectiveState(const char* value) {
    if (!value || !value[0] || value[1]) return ParazitObjectiveState::Unknown;
    switch (value[0]) {
    case '0': return ParazitObjectiveState::Open;
    case '1': return ParazitObjectiveState::Complete;
    case '2': return ParazitObjectiveState::Failed;
    default: return ParazitObjectiveState::Unknown;
    }
}

inline char ParazitObjectiveSymbol(ParazitObjectiveState state) {
    switch (state) {
    case ParazitObjectiveState::Complete: return '+';
    case ParazitObjectiveState::Open: return '-';
    case ParazitObjectiveState::Failed: return 'X';
    default: return '?';
    }
}

#endif
