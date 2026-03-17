
/* Function: writeBuf
 * ------------------
 * Writes the contents of buf with size len to the file descriptor fdOut
 * @param fdOut - the file descriptor where the data will be written
 * @param buf - the buffer to write
 * @param len - the number of bytes in the buffer
 */
void writeBuf(int fdOut, char* buf, ssize_t len){
    int bytesWritten = 0
    while(bytesWritten < len){
        ssize_t actuallyWritten = write(fd, buf, len);
        if(actuallyWritten == -1){
            return;
        }
        bytesWritten += actuallyWritten;
    }
    return
}

/* Function: dualEcho
 * ------------------
 * Writes all input from fdIn to both fdOut1 and fdOut2
 * @param fdIn - the file descriptor to read from (until EOF)
 * @param fdOut1 - the first output file descriptor (ignore if -1)
 * @param fdOut2 - the second output file descriptor (ignore if -1)
 */
void dualEcho(int fdIn, int fdOut1, int fdOut2){
    ssize_t bytesRead = -1;
    // Maintaining a fixed length on the stack

    while (bytesRead != 0) {
        char buf[1024]; 

        bytesRead = read(fdIn, buf, 1024); // Reading in 1024 

        if(bytesRead == -1){
            return;
        }

        if(fdOut1 != -1){
            writeBuf(fdOut1, buf, bytesRead);
        }

        if(fdOut2 != -1){
            writeBuf(fdOut2, buf, bytesRead);
        }
    }

}


// CS 110 Practice Midterm 2
static void duet(int incoming, char *one[], char *two[], int outgoing){
    int fds[2];
    pipe2(fds, O_CLOEXEC);

    pid_t pid = fork()
    if (pid != 0) {
        pid_t pid2 = fork();
        if(pid2 != 0){
            int status1;
            int status2;
            close(fds[0]);
            close(fds[1]);
            waitpid(pid, &status1, 0);
            waitpid(pid2, &status2, 0);
            close(incoming);
            close(outgoing);
        } else {
            dup2(outgoing, STDOUT_FILENO);
            dup2(fds[0], STDIN_FILENO)
            close(incoming);
            close(outgoing);
            execvp(two[0], two);
        }
    } else {
        dup2(incoming, STDIN_FILENO);
        dup2(fds[1], STDOUT_FILENO);
        close(incoming);
        close(outgoing);
        execvp(one[0], one);

    }
}

/* mplement the full thyme.c program. Your implementation should execute the program being
timed, wait for it to finish, and then print how long it took. (You may not use system,
mysystem, popen, subprocess, or any other functions implemented in terms of fork,
execvp, and so forth. You must explicitly call fork, execvp, etc. in the code you write.)*/

int main(int argc, char *argv[]) {
    timespec start;
    timespec end;
    clock_gettime(CLOCK_REALTIME, &start);
    pid_t pid = fork();

    if(pid == 0){ // We are in child process
        execvp(argv[0], argv);
        return;  // Just to be safe
    }
    // We are in parent process
    waitpid(pid, NULL, 0);
    clock_gettime(CLOCK_REALTIME, &end);
    print_elapsed_time(&start, &end);
}

/* Implement the findexec function, which has the following prototype:
void findexec(char *root, char *pattern, char *command[]);
This findexec function runs two sister processes—the first running find and a second running
xargs—such that the standard output of the first leads to the standard input of the second. The
root and pattern parameters shape how the first process does its job, and command is a
NULL-terminated vector of arguments that shape how the second process does its job. Restated,
the root, pattern, and command parameters prompt findexec to do the same thing that the
following command would have achieved in stsh:
stsh> find root -name pattern -print | xargs command */

void findexec(char* root, char* pattern, char* command[]){
    int fds[2];
    pipe2(fds, O_CLOEXEC);
    pid_t pid = fork();
    if (pid == 0) { 
        dup2(fds[1], STDOUT_FILENO);
        char* argv[6];
        argv[0] = "find";
        argv[1] = root;
        argv[2] = "-name";
        argv[3] = pattern;
        argv[4] = "-print";
        argv[5] = NULL;
        execvp(argv[0], argv);
    }
    pid_t pid2 = fork();
    if(pid2 == 0){
        size_t count = countTokens(command);
        char* new_argv[count + 2];
        new_argv[0] = "xargs";
        for (int i = 1; i < count; i++) {
            new_argv[i + 1] = command[i];
        }
        new_argv[count + 1] = NULL;
        dup2(fds[0], STDIN_FILENO);
        execvp(new_argv[0], new_argv);
    }
    close(fds[0]);
    close(fds[1]);
    waitpid(pid, NULL, 0);
    waitpid(pid2, NULL, 0);
    return;
}


/* There are artificial intelligence simulators for many games, including tic-tac-toe, checkers, chess,
go, etc. Often, an AI improves by playing games against other simulators (or even against itself).
For this problem, you will write a program, game_sim, that runs two game-playing programs and
pits them against one another. Your simulator will pass STDOUT from the first program to STDIN of
the second program, and vice-versa until both programs terminate. In other words, the first
program will produce a move and print it to its STDOUT, and the second program will expect its
STDIN to be the first move. Then the second program will print out its move to STDOUT, and the
first program will expect it. This continues until the game terminates. The first game will be
responsible for making the first move and will also be responsible for printing the output of the
game to the terminal (to STDERR, which you can ignore). The way you will run the simulation
will be as follows:
./game_sim ./game_engine1 ./game_engine2 */

int main(int argc, char **argv){
    char* game_engine1 = argv[1]; // String
    char* game_engine2 = argv[2]; // String

    int fds12[2];
    int fds21[2];
    pipe2(fds12, O_CLOEXEC);
    pipe2(fds21, O_CLOEXEC);

    pid_t pid = fork();
    if(pid == 0){
        dup2(fds12[1], STDOUT_FILENO);
        dup2(fds21[0], STDIN_FILENO);
        // dup2(fds12[1], STDERR_FILENO); We don't need this ignore STDERR
        char* args[] = {game_engine1, NULL}
        execvp(args[0], args);
    }
    pid_t pid2 = fork();
    if(pid2 == 0){
        dup2(fds12[0], STDIN_FILENO);
        dup2(fds21[1], STDOUT_FILENO);
        char* args[] = {game_engine2, "p2", NULL};
        execvp(args[0], args);
    }

    close(fds12[0]); close(fds12[1]);
    close(fds21[0]); close(fds21[1]);

    waitpid(pid, NULL, 0);
    waitpid(pid2, NULL, 0);
}


void sleepsort(vector<int> numbers){
    pid_t pidsArray[numbers.size()];
    for (int i = 0; i < numbers.size(); i++){
        pid_t pid = fork();
        if(pid == 0){
            sleep(numbers[i]);
            cout << numbers[i] << endl;
            exit(0);
        }
        pidsArray[i] = pid
    }

    for (int i = 0; i < numbers.size(); i++){
        waitpid(pidsArray[i], NULL, 0);
    }

    return;

}


static void duet(int incoming, char *one[], char *two[], int outgoing){
    int fds[2];
    pipe2(fds, O_CLOEXEC);
    pid_t pid = fork();
    if(pid == 0){
        dup2(fds[1], STDOUT_FILENO);
        dup2(incoming, STDIN_FILENO);
        close(incoming);
        close(outgoing);
        execvp(one[0], one);
    }
    pid_t pid2 = fork();
    if(pid2 == 0) {
        dup2(fds[0], STDIN_FILENO);
        dup2(outgoing, STDOUT_FILENO);
        close(incoming);
        close(outgoing);
        execvp(two[0], two);
    }

    close(fds[0]);
    close(fds[1]);
    close(incoming);
    close(outgoing);
    waitpid(pid, NULL, 0);
    waitpid(pid2, NULL, 0);
    return;
}

int read_line(int fd, char *buf, int buf_len) {
    // reads up to and including a newline (or EOF) from fd
    // replaces newline with null terminator
    // only reads up to buf_len - 1 bytes
    // @param fd: the file descriptor to read from
    // @param buf: the buffer to populate
    // @param buf_len: the size of the buffer
    // @return: the number of bytes read, not including
    //          the newline. Can be 0 if at end of file

    int totalChars = 0;
    while (totalChars != buf_len -1){
        ssize_t bytesRead = read(fd, buf, 1);
        if (bytesRead == 0) {
            buf[totalChars + 1] = NULL;
            return totalChars -1;
        }
        if (bytesRead == -1){
            return -1; // Something went wrong
        }
        if(buf[totalChars] == '\n'){
            buf[totalChars] = NULL;
            return totalChars - 1;
        }
        totalChars++;
    }
    buf[totalChars + 1] = NULL;
    return buf_len -1;
}
