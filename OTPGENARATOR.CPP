// otp_generator_queue.cpp
// Simple OTP Generator using Queue (for learning Data Structures)
//
// Features:
//   - Uses std::queue to store OTP requests
//   - Each "request" enqueues an OTP for a user
//   - "process" dequeues and shows the next OTP to send
//   - "show" displays all pending OTPs in the queue
//
// Build (MinGW g++):
//   g++ -std=c++17 otp_generator_queue.cpp -o otp_gen
// Run (PowerShell or CMD):
//   .\otp_gen

#include <iostream>
#include <string>
#include <queue>
#include <random>
#include <chrono>

using namespace std;

// Structure to represent one OTP request
struct OTPRequest {
    string user;        // username / phone / email identifier
    string otp;         // the actual OTP code
    long long created;  // timestamp when OTP was generated (seconds)
};

// Generate a random numeric OTP of given length
string generateOTP(mt19937 &rng, int length = 6) {
    uniform_int_distribution<int> dist(0, 9);
    string code;
    code.reserve(length);
    for (int i = 0; i < length; ++i) {
        code.push_back(static_cast<char>('0' + dist(rng)));
    }
    return code;
}

// Get current time in seconds (for info only)
long long nowSeconds() {
    using namespace std::chrono;
    return duration_cast<seconds>(system_clock::now().time_since_epoch()).count();
}

void printMenu() {
    cout << "========== OTP GENERATOR (QUEUE DEMO) ==========\n";
    cout << "Commands:\n";
    cout << "  request <user>   -> generate OTP and enqueue for user\n";
    cout << "  process          -> process (dequeue) next OTP request\n";
    cout << "  show             -> show all pending OTPs in queue\n";
    cout << "  help             -> show this help again\n";
    cout << "  exit             -> quit program\n";
    cout << "================================================\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // RNG setup
    random_device rd;
    mt19937 rng(rd());

    queue<OTPRequest> otpQueue;  // our main data structure: FIFO queue

    printMenu();

    string line;
    while (true) {
        cout << "\n> ";
        if (!getline(cin, line)) {
            // EOF or input error
            break;
        }

        if (line.empty()) {
            continue;
        }

        // Very simple command parsing
        // Extract first word as command
        string cmd;
        string arg;
        {
            // find first space
            size_t pos = line.find(' ');
            if (pos == string::npos) {
                cmd = line;      // only one word
            } else {
                cmd = line.substr(0, pos);
                arg = line.substr(pos + 1);  // rest is argument
            }
        }

        if (cmd == "request") {
            if (arg.empty()) {
                cout << "usage: request <user>\n";
                continue;
            }
            // Generate OTP
            string code = generateOTP(rng, 6);
            OTPRequest req{arg, code, nowSeconds()};
            otpQueue.push(req);
            cout << "OTP generated for user '" << arg << "': " << code << "\n";
            cout << "(In real life you would send this via SMS/Email.)\n";

        } else if (cmd == "process") {
            if (otpQueue.empty()) {
                cout << "No pending OTP requests in the queue.\n";
            } else {
                OTPRequest next = otpQueue.front();
                otpQueue.pop();
                cout << "Processing next OTP request:\n";
                cout << "  User : " << next.user << "\n";
                cout << "  OTP  : " << next.otp << "\n";
                cout << "  Time : " << next.created << " (epoch seconds)\n";
            }

        } else if (cmd == "show") {
            if (otpQueue.empty()) {
                cout << "Queue is empty. No pending OTPs.\n";
            } else {
                cout << "Pending OTP requests (front to back):\n";

                // Copy the queue to iterate without destroying original
                queue<OTPRequest> temp = otpQueue;
                int idx = 1;
                while (!temp.empty()) {
                    OTPRequest cur = temp.front();
                    temp.pop();
                    cout << "  #" << idx++
                         << " | user: " << cur.user
                         << " | otp: " << cur.otp
                         << " | created: " << cur.created << "\n";
                }
            }

        } else if (cmd == "help") {
            printMenu();

        } else if (cmd == "exit") {
            cout << "Exiting OTP generator. Bye!\n";
            break;

        } else {
            cout << "Unknown command. Type 'help' to see options.\n";
        }
    }

    return 0;
}