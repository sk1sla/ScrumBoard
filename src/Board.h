#pragma once

#include <string>
#include <vector>
#include "json.hpp"
#include "Developer.h"
#include "Task.h"

using json = nlohmann::ordered_json;

class Board {
public:
    Board();

    int add_developer(const std::string& name);
    bool remove_developer(int developerId);
    const std::vector<Developer>& get_developers() const;

    int add_task(const std::string& title, const std::string& description = "");
    bool remove_task(int taskId);
    const std::vector<Task>& get_tasks() const;

    bool assign_task(int taskId, int developerId);
    bool change_status(int taskId, TaskStatus newStatus);

    bool save_to_file(const std::string& filename) const;
    bool load_from_file(const std::string& filename);

private:
    std::vector<Developer> m_developers;
    std::vector<Task> m_tasks;

    int m_nextDevId = 1;
    int m_nextTaskId = 1;
};