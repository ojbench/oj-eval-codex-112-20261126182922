#include "../src.hpp"
#include <cassert>

void check(const string& command, const vector<string>& expected) {
    final::arguments args(command);
    assert(args.argc() == static_cast<int>(expected.size()));
    for (int i = 0; i < args.argc(); ++i) {
        assert(string(args.argv()[i]) == expected[i]);
    }
    assert(args.argv()[args.argc()] == nullptr);
}

int main() {
    final::arguments empty;
    assert(empty.argc() == 0 && empty.argv() == nullptr);
    check("ls -al /usr/bin", {"ls", "-al", "/usr/bin"});
    check("", {});
    check("   ", {});
    check("  a   b ", {"a", "b"});
    check("x", {"x"});
    check("a\tb c", {"a\tb", "c"});
    check(string(100000, 'x'), {string(100000, 'x')});

    final::shell sh;
    for (int pid = 0; pid < 1000; ++pid) {
        sh.run(pid, "hello world", [](int argc, char** argv) {
            assert(argc == 2);
            assert(string(argv[0]) == "hello");
            argv[0][0] = 'H';
        });
    }
    sh.run(0, "ignored", [](int argc, char** argv) {
        assert(argc == 2 && string(argv[0]) == "Hello");
    });
    for (int pid = 0; pid < 500; ++pid) {
        assert(sh.subprocessExit(pid, 42) == 42);
    }
    const auto running = sh.getRunningList();
    assert(running.size() == 500 && running.front() == 500);
}
