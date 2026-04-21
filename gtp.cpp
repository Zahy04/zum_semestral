#include "gtp.hpp"
#include <iostream>
#include <sstream>
#include <cctype>

using namespace std;

Gtp::Gtp() {
    known_commands = {
        "protocol_version", 
        "name", 
        "version", 
        "known_command",
        "list_commands", 
        "boardsize", 
        "clear_board", 
        "play",
        "genmove", 
        "quit", 
        "komi", 
        "time_settings",
        "time_left"
    };
}

int Gtp::charToCol(char c) {
    c = toupper(c);
    if (c >= 'J') return c - 'A' - 1;
    return c - 'A';
}

void Gtp::loop() {
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        stringstream ss(line);
        string token, id = "", cmd = "";
        ss >> token;

        if (!token.empty() && isdigit(token[0])) {
            id = token;
            ss >> cmd;
        } else {
            cmd = token;
        }

        if (cmd.empty()) continue;

        string ok_prefix  = "=" + (id.empty() ? "" : id) + " ";
        string err_prefix = "?" + (id.empty() ? "" : id) + " ";

        if (cmd == "protocol_version") { cout << ok_prefix << "2\n\n"; }
        else if (cmd == "name") { cout << ok_prefix << "TopLeftBot_OOP\n\n"; }
        else if (cmd == "version") { cout << ok_prefix << "2.0\n\n"; }
        else if (cmd == "known_command") {
            string query_cmd; ss >> query_cmd;
            cout << ok_prefix << (known_commands.count(query_cmd) > 0 ? "true" : "false") << "\n\n";
        }
        else if (cmd == "list_commands") {
            cout << ok_prefix << "\n";
            for (const string& c : known_commands) cout << c << "\n";
            cout << "\n";
        }
        else if (cmd == "boardsize") {
            int size;
            if (!(ss >> size) || size != 9) cout << err_prefix << "unacceptable size\n\n";
            else { engine.clearBoard(); cout << ok_prefix << "\n\n"; }
        }
        else if (cmd == "clear_board") { 
            engine.clearBoard();
            cout << ok_prefix << "\n\n"; 
        }
        else if (cmd == "play") {
            string color_str, vertex;
            ss >> color_str >> vertex;
            for (char& ch : vertex) ch = toupper(ch);

            int c_color = (toupper(color_str[0]) == 'B') ? 1 : -1; 
            
            if (vertex == "PASS" || vertex == "pass") {
                if (engine.play(c_color, -1, -1)) cout << ok_prefix << "\n\n";
                else cout << err_prefix << "illegal move\n\n";
            } else {
                int col = charToCol(vertex[0]);
                int row = stoi(vertex.substr(1)) - 1;
                
                if (engine.play(c_color, row, col)) cout << ok_prefix << "\n\n";
                else cout << err_prefix << "illegal move\n\n";
            }
        }
        else if (cmd == "genmove") {
            string color_str; ss >> color_str;
            int c_color = (toupper(color_str[0]) == 'B') ? 1 : -1;
            cout << ok_prefix << engine.genMove(c_color) << "\n\n";
        }
        else if (cmd == "quit") { cout << ok_prefix << "\n\n"; cout.flush(); break; }
        else if (cmd == "komi" || cmd == "time_settings" || cmd == "time_left") { cout << ok_prefix << "\n\n"; }
        else { cout << err_prefix << "unknown command\n\n"; }

        cout.flush();
    }
}