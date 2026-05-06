#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

using namespace std;


int main(int argc, char *argv[]) {
    string cmd;

    while (true) {
        cout << "closh> ";
        if (!getline(cin, cmd) || cmd == "exit") {
            break;
        }

        if (cmd.empty()) continue;

        int count;
        cout << "count> ";
        cin >> count;
        
        char mode;
        cout << "[p]arallel or [s]equential> ";
        cin >> mode;
        cin.ignore(); // Clear the newline character

        if (count < 1 || count > 9) {
            cout << "Please enter a count between 1 and 9." << endl;
            continue;
        }

        pid_t pids[10]; // Array to store PIDs for parallel mode

        for (int i = 0; i < count; i++) {
            pid_t current_pid = fork(); 

            if (current_pid < 0) {
                fprintf(stderr, "Fork failed\n");
                exit(1);
            } 
            else if (current_pid == 0) {

                printf("Hello, I am the child process! My PID is %d\n", getpid());
                
                char *myargs[2];
                myargs[0] = strdup(cmd.c_str()); 
                myargs[1] = NULL; 

                execvp(myargs[0], myargs);

            
                fprintf(stderr, "Exec failed\n");
                exit(1);
            } 
            else {
                // Parent process
                if (mode == 's') {
                    // sequential 
                    int wc = waitpid(current_pid, NULL, 0);
                    printf("Child %d finished. Parent PID: %d\n", wc, getpid());
                } else {
                    // Parallel: store the PID to wait later 
                    pids[i] = current_pid;
                }
            }
        }

        // parallel waiting
        if (mode == 'p') {
            for (int j = 0; j < count; j++) {
                int wc = waitpid(pids[j], NULL, 0);
                printf("Child %d finished. Parent PID: %d\n", wc, getpid());
            }
        }
    }
    return 0;
}