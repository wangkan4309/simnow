#ifndef ENV_H
#define ENV_H

#include <fstream>
#include <string>
#include <unordered_map>

class EnvLoader {
public:
    const char* get(const char* key)
    {
        ensureLoaded();
        if (key == nullptr) {
            return "";
        }
        auto it = values_.find(key);
        if (it == values_.end()) {
            return "";
        }
        return it->second.c_str();
    }

private:
    bool loaded_ = false;
    std::unordered_map<std::string, std::string> values_;

    static std::string trim(const std::string& s)
    {
        size_t l = 0;
        while (l < s.size() && (s[l] == ' ' || s[l] == '\t' || s[l] == '\r' || s[l] == '\n')) ++l;
        size_t r = s.size();
        while (r > l && (s[r - 1] == ' ' || s[r - 1] == '\t' || s[r - 1] == '\r' || s[r - 1] == '\n')) --r;
        return s.substr(l, r - l);
    }

    void loadFile(const char* path)
    {
        std::ifstream in(path);
        if (!in.is_open()) {
            return;
        }
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            line = trim(line);
            if (line.empty() || line[0] == '#') {
                continue;
            }
            size_t eq = line.find('=');
            if (eq == std::string::npos || eq == 0) {
                continue;
            }
            std::string key = trim(line.substr(0, eq));
            std::string val = trim(line.substr(eq + 1));
            if (!key.empty()) {
                values_[key] = val;
            }
        }
    }

    void ensureLoaded()
    {
        if (loaded_) return;
        loaded_ = true;
        loadFile(".env");
        loadFile("..\\.env");
        loadFile("..\\..\\.env");
    }
};

static EnvLoader env;

#endif
