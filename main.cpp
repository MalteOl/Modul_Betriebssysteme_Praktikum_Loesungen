#include <cerrno>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>

using namespace std;

void handle_SIGCONT(string pid) {
    // Continue (fortsetzen, wenn angehalten)
    if (stoi(pid) > 0) {
        kill(stoi(pid), SIGCONT);

        // Kind anhalten
    }
}

void handle_SIGTERM(string pid) {
    // Beendigungssignal (termination signal)
    if (stoi(pid) > 0) {
        kill(stoi(pid), SIGTERM);             // Kind anhalten
    }
}

void handle_SIGTSTP(string pid)
{
    if (stoi(pid) > 0) {
        kill(stoi(pid), SIGSTOP);             // Kind anhalten
    }
    // sonst: nichts tun, Shell selbst soll nicht stoppen
}

void handle_SIGCHLD(int signum)
{


}


int main()
{

    vector<pid_t> history; // Liste aller PIDs
    vector<char> state;
    string line;


    signal(SIGCHLD,handle_SIGCHLD);


    while (true) {
        cout << "p2> ";
        if (!getline(cin, line)) {
            break;
        }

        // Zusatz 1.3

        pid_t finished;

        do {
            finished = waitpid(-1, nullptr, WNOHANG);
        } while (finished > 0 || (finished == -1 && errno == EINTR));

        if (finished == -1 && errno != ECHILD) {
            perror("waitpid");
        }

        // ende 1.3

        istringstream input(line);
        vector<string> args;
        string word;


        while (input >> word) { // Input einlesen
            args.push_back(word);
        }

        if (args.empty()) {
            continue;
        }

        if (args.size() == 1 && args[0] == "exit") {
            // gucken, ob es noch einen laufenden Prozess gibt
            bool running = false;
            for (int i = 0; i < state.size(); ++i) {
                if (state[0] == 'R') {
                    cout << "Prozess " << history[i] << " läuft noch.\n";
                    running = true;
                    break;
                }
            }
            if (running) {
                continue;  // Zurück zum Prompt
            }
            break;
        }

        int status = 0;
        pid_t changed = waitpid(-1, &status, WNOHANG|WUNTRACED|WCONTINUED);

        if (args.size() == 1 && args[0] == "jobs") {
            // // Status aller PIDs live abfragen
            for (size_t i = 0; i < history.size(); ++i) {
                cout << history[i] << ' ' << state[i] << '\n';

                if(WIFSTOPPED(status)) { // else if(pid > 0)
                    state[i]='S';
                }
                else if(WIFCONTINUED(status)){
                    state[i]='R';
                }

                else if (WIFEXITED(status) || WIFSIGNALED(status))
                    state[i]='T';
            }
            continue;
        }

        if (args.size() == 1 && args[0] == "history-proc") {
            for (pid_t savedPid : history) {
                cout << savedPid << '\n';
            }
            continue;
        }
        if(args.at(0) == "stop" || args.at(0) == "term" || args.at(0) == "cont") {
            if (args.size() == 2) {
                if (args.at(0) == "stop") {
                    handle_SIGTSTP(args.at(1));
                    continue;
                } /*else {
                    break;
                }*/

                else if (args.at(0) =="cont") {
                    handle_SIGCONT(args.at(1));
                    continue;
                }

                else if (args.at(0) =="term") {
                    handle_SIGTERM(args.at(1));
                    continue;
                }
            } else {
                cout<<"PID missing"<<endl;

            }
            continue;
        }


        // Zusatz 1.1 & 1.2

        bool background = args.back() == "&";

        if (background) {
            args.pop_back();

            if (args.empty()) {
                cerr << "Vor & fehlt ein Programmname.\n";
                continue;
            }
        }
        //ende

        // Warum char*?
        vector<char*> argv;
        for (string& arg : args) {
            argv.push_back(arg.data());
        }
        argv.push_back(nullptr);


        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            continue;
        }

        if (pid == 0) {
            execvp(argv[0], argv.data());
            perror(argv[0]);
            _exit(127); // Wird das Kindprozess sofort beendet, was würde passieren, wenn das exit nicht da ist? zweite Shell starten
        }

        cout << "PID: " << pid << endl;
        history.push_back(pid);
        state.push_back('R');

        //Präsenztermin Hintergrundprozess
        if(background) {
            continue;
        }


        pid_t result;
        do {
            result = waitpid(pid, nullptr, 0);
        } while (result == -1 && errno == EINTR);

        if (result == -1) {
            perror("waitpid");
            continue;
        }
    }

    return 0;
}