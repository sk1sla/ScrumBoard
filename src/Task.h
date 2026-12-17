#pragma once

#include "json.hpp"
#include<string>

enum class TaskStatus {
    Backlog,
    Assigned,
    InProgress,
    Blocked,
    Done
};

const bool TransitionTable[5][5] = {
    { false,   true,     false,      false,   false },
    { false,   false,    true,       true,    false },
    { false,   false,    false,      true,    true  },
    { false,   false,    true,       false,   false },
    { true,    true,     true,       true,    true },
};

inline bool is_valid_transition(TaskStatus from, TaskStatus to) {
    return TransitionTable[static_cast<int>(from)][static_cast<int>(to)];
}

struct Task {
    int id;
    std::string title;
    std::string description;
    TaskStatus status = TaskStatus::Backlog;
    int devId = -1;

    Task() = default;
    Task(int id, std::string title, std::string description = ""): id(id), title(title), description(description) {}
    
    inline std::string getStatusString(TaskStatus status) const {
        switch (status) {
            case TaskStatus::Backlog: return "Backlog";
            case TaskStatus::Assigned: return "Assigned";
            case TaskStatus::InProgress: return "In Progress";
            case TaskStatus::Blocked: return "Blocked";
            case TaskStatus::Done: return "Done";
            default: return "Unknown";
        }
    }
};

inline void to_json(nlohmann::json& j, const Task& t) {
    j = nlohmann::json{
        {"id", t.id}, 
        {"title", t.title},
        {"description", t.description},
        {"status", t.status},
        {"devId", t.devId}
    };
}

inline void from_json(const nlohmann::json& j, Task& t) {
    j.at("id").get_to(t.id);
    j.at("title").get_to(t.title);
    j.at("description").get_to(t.description);
    j.at("status").get_to(t.status);
    j.at("devId").get_to(t.devId);
}