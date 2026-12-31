// LinkForge | Each run has a coordinator and three Linux child processes.
#include <iostream>
#include <sstream>
#include <string>
#include <cstring>
#include <cctype>
#include <cerrno>
#include <csignal>
#include <ctime>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <semaphore.h>
using namespace std;

const int limit = 500;
struct Shared {
    char text[limit + 1];
    sem_t ready;  // P2 signals that writing has finished
    sem_t copied; // P3 signals that it has a private copy
};

int delayUs = 500000;

// Each event fits in one atomic write to the Linux output pipe.
void event(string stage, string message) {
    string line = stage + "\t" + to_string(getpid()) + "\t" + message + "\n";
    if (write(1, line.data(), line.size()) < 0) _exit(1);
}

void check(bool ok, const char* label) {
    if (!ok) { perror(label); _exit(1); }
}

void waitFor(sem_t* signal) {
    timespec end;
    check(clock_gettime(CLOCK_REALTIME, &end) == 0, "clock");
    end.tv_sec += 8;
    while (sem_timedwait(signal, &end) == -1)
        if (errno != EINTR) check(false, "semaphore wait");
}

// One sender per pipe. Closing the last writer tells the reader it is done.
void sendText(int fd, const string& text) {
    check(write(fd, text.data(), text.size()) == (ssize_t)text.size(), "write");
    close(fd);
}

string receive(int fd) {
    string text;
    char c;
    int n;
    while ((n = read(fd, &c, 1)) == 1) text += c;
    check(n == 0, "read");
    close(fd);
    return text;
}

void receiver(int input, int output) {
    string raw = receive(input);
    event("received", raw);
    usleep(delayUs);
    sendText(output, raw);
}

void processor(int input, Shared* box) {
    string raw = receive(input);
    event("processing", "Normalizing spaces and converting to uppercase");
    istringstream words(raw);
    string word, clean;
    while (words >> word) {
        if (!clean.empty()) clean += ' ';
        for (unsigned char c : word) clean += toupper(c);
    }
    // Normalization can only shorten the validated ASCII input.
    strcpy(box->text, clean.c_str());
    usleep(delayUs);
    event("stored", clean);
    check(sem_post(&box->ready) == 0, "post ready");
    waitFor(&box->copied);
    event("ack", "Copy confirmed by P3");
}

void analyst(Shared* box) {
    event("waiting", "Waiting for the ready semaphore");
    waitFor(&box->ready);
    string text = box->text;
    event("reading", text);
    check(sem_post(&box->copied) == 0, "post copied");
    usleep(delayUs);
    istringstream input(text);
    string word, longest;
    int count = 0, letters = 0;
    while (input >> word) {
        count++;
        if (word.size() > longest.size()) longest = word;
        for (unsigned char c : word) if (isalpha(c)) letters++;
    }
    event("result", to_string(count) + " " + to_string(text.size()) + " "
          + to_string(letters) + " " + longest);
}

int main(int argc, char** argv) {
    if (argc == 2 && string(argv[1]) == "--fast") delayUs = 0;
    string text;
    getline(cin, text);
    bool valid = text.size() <= limit && text.find_first_not_of(" ") != string::npos;
    for (unsigned char c : text) if (c < 32 || c > 126) valid = false;
    if (!valid) {
        cerr << "Enter 1-500 printable ASCII characters with some non-space text.\n";
        return 1;
    }
    signal(SIGPIPE, SIG_IGN);
    Shared* box = (Shared*)mmap(nullptr, sizeof(Shared), PROT_READ | PROT_WRITE,
                               MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    check(box != MAP_FAILED, "mmap");
    check(sem_init(&box->ready, 1, 0) == 0, "init ready");
    check(sem_init(&box->copied, 1, 0) == 0, "init copied");
    int first[2], second[2];
    check(pipe(first) == 0 && pipe(second) == 0, "pipe");
    event("start", "Coordinator created two pipes and shared memory");
    pid_t p1 = fork();
    check(p1 >= 0, "fork P1");
    if (p1 == 0) {
        close(first[1]); close(second[0]);
        receiver(first[0], second[1]);
        _exit(0);
    }
    close(first[0]); close(second[1]);
    pid_t p2 = fork();
    check(p2 >= 0, "fork P2");
    if (p2 == 0) {
        close(first[1]);
        processor(second[0], box);
        _exit(0);
    }
    close(second[0]);
    pid_t p3 = fork();
    check(p3 >= 0, "fork P3");
    if (p3 == 0) {
        close(first[1]);
        analyst(box);
        _exit(0);
    }
    sendText(first[1], text);
    bool success = true;
    for (pid_t child : {p1, p2, p3}) {
        int status;
        if (waitpid(child, &status, 0) < 0 || !WIFEXITED(status) || WEXITSTATUS(status))
            success = false;
    }
    sem_destroy(&box->ready);
    sem_destroy(&box->copied);
    munmap(box, sizeof(Shared));
    if (!success) return 1;
    event("done", "All three children exited and resources were released");
}
