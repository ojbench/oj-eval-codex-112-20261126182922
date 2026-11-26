#ifndef FINAL_ARGUMENTS_HPP
#define FINAL_ARGUMENTS_HPP

#include <string>
#include <cstring>
#include <vector>
#include <map>
#include <functional>

using std::pair;
using std::string;
using std::vector;
using std::map;
using std::function;

namespace final {
class arguments {
private:
    int _argc;
    char** _argv;

public:
    arguments() : _argc(0), _argv(nullptr) {}

    explicit arguments(const string& cmd) : _argc(0), _argv(nullptr) {
        for (string::size_type i = 0; i < cmd.size(); ++i) {
            if (cmd[i] != ' ' && (i == 0 || cmd[i - 1] == ' ')) {
                ++_argc;
            }
        }

        // Value initialization also supplies the conventional argv[argc] sentinel.
        _argv = new char*[_argc + 1]();
        int index = 0;
        try {
            string::size_type pos = 0;
            while (pos < cmd.size()) {
                if (cmd[pos] == ' ') {
                    ++pos;
                    continue;
                }
                const string::size_type start = pos;
                while (pos < cmd.size() && cmd[pos] != ' ') {
                    ++pos;
                }
                const string::size_type length = pos - start;
                _argv[index] = new char[length + 1];
                std::memcpy(_argv[index], cmd.data() + start, length);
                _argv[index][length] = '\0';
                ++index;
            }
        } catch (...) {
            for (int i = 0; i < index; ++i) {
                delete[] _argv[i];
            }
            delete[] _argv;
            throw;
        }
    }

    ~arguments() {
        for (int i = 0; i < _argc; ++i) {
            delete[] _argv[i];
        }
        delete[] _argv;
    }

    int argc() const { return _argc; }
    char** argv() const { return _argv; }
};

class shell {
private:
    map<int, arguments> running_list;
public:
    shell() = default;

    void run(int pid, const string& cmd, const function<void(int, char**)>& invoked) {
        running_list.emplace(pid, cmd);
        invoked(running_list[pid].argc(), running_list[pid].argv());
    }

    int subprocessExit(int pid, int return_value) {
        running_list.erase(pid);
        return return_value;
    }
    vector<int> getRunningList() const {
        vector<int> rt;
        for (auto& pair:running_list)rt.push_back(pair.first);
        return rt;
    }
};
}

#endif
