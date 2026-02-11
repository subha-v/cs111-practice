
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