#pragma once

#include "json.hpp"
#include<string>

struct Developer {
    int id;
    std::string name;

    Developer() = default;
    Developer(int devId, std::string devName): id(devId) , name(devName) {}
};

inline void to_json(nlohmann::json& j, const Developer& d) {
    j = nlohmann::json{
        {"id", d.id},
        {"name", d.name}
    };
}

inline void from_json(const nlohmann::json& j, Developer& d) {
    j.at("id").get_to(d.id);
    j.at("name").get_to(d.name);
}