#include "Board.h"
#include <iostream>
#include <fstream>
#include <exception>

Board::Board() {
    m_nextDevId = 1;
    m_nextTaskId = 1;
}

int Board::add_developer(const std::string& name) {
    int id = m_nextDevId++;
    m_developers.emplace_back(id, name);
    return id;
}

bool Board::remove_developer(int developerId) {
    for (size_t i = 0; i < m_developers.size(); i++) {
        if (m_developers[i].id == developerId) {

            m_developers.erase(m_developers.begin() + i);
            
            for (size_t i = 0; i < m_tasks.size(); i++) {
                if (m_tasks[i].devId == developerId) {
                    m_tasks[i].devId = -1;
                    m_tasks[i].status = TaskStatus::Backlog;
                }
            }
            return true;
        }
    }
    return false;
}

const std::vector<Developer>& Board::get_developers() const {
    return m_developers;
}

int Board::add_task(const std::string& title, const std::string& description) {
    int id = m_nextTaskId++;
    m_tasks.emplace_back(id, title, description);
    return id;
}

bool Board::remove_task(int taskId) {
    for (size_t i = 0; i < m_tasks.size(); i++) {
        if (m_tasks[i].id == taskId) {
            m_tasks.erase(m_tasks.begin() + i);
            return true;
        }
    }
    return false;
}

const std::vector<Task>& Board::get_tasks() const {
    return m_tasks;
}

bool Board::assign_task(int taskId, int developerId) {
    for (size_t i = 0; i < m_tasks.size(); i++) {
        if (m_tasks[i].id == taskId) {

            if (developerId == -1) {
                m_tasks[i].devId = -1;
                m_tasks[i].status = TaskStatus::Backlog;
                return true;
            }

            m_tasks[i].devId = developerId;

            if (m_tasks[i].status == TaskStatus::Backlog) {
                m_tasks[i].status = TaskStatus::Assigned;
            }

            return true;
        }
    }
    return false;
}

bool Board::change_status(int taskId, TaskStatus newStatus) {
    for (size_t i = 0; i < m_tasks.size(); i++) {
        if (m_tasks[i].id == taskId && is_valid_transition(m_tasks[i].status, newStatus)) {
            m_tasks[i].status = newStatus;
            return true;
        }
    }
    return false;
}

bool Board::save_to_file(const std::string& filename) const {
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    json devs_array = json::array();

    for (size_t i = 0; i < m_developers.size(); i++) {
        json dev_obj;
        dev_obj["id"] = m_developers[i].id;
        dev_obj["name"] = m_developers[i].name;
        devs_array.push_back(dev_obj);
    }

    json tasks_array = json::array();

    for (size_t i = 0; i < m_tasks.size(); i++) {
        json task_obj;
        task_obj["id"] = m_tasks[i].id;
        task_obj["title"] = m_tasks[i].title;
        task_obj["description"] = m_tasks[i].description;
        task_obj["status"] = m_tasks[i].status;
        task_obj["devId"] = m_tasks[i].devId;
        tasks_array.push_back(task_obj);
    }

    json data;
    data["devs"] = devs_array;
    data["tasks"] = tasks_array;
    data["nextDevId"] = m_nextDevId;
    data["nextTaskId"] = m_nextTaskId;

    file << data.dump(4);

    bool success = file.good();

    file.close();

    return success;
}

bool Board::load_from_file(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    try {
        json j;
        file >> j;

        std::vector<Developer> newDevelopers = j.at("devs").get<std::vector<Developer>>();

        std::vector<Task> newTasks = j.at("tasks").get<std::vector<Task>>();

        int newNextDevId = j.at("nextDevId").get<int>();
        int newNextTaskId = j.at("nextTaskId").get<int>();

        m_developers = newDevelopers;
        m_tasks = newTasks;

        m_nextDevId = newNextDevId;
        m_nextTaskId = newNextTaskId;

        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "Load error: "<< e.what() << std::endl;

        return false;
    }
}