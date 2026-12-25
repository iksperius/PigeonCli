//
// Created by kacper on 11/10/26.
//

#include "history.h"

#include <deque>
#include <filesystem>
#include <fstream>
#include <optional>

#include "ansi_esc_helper.h"
#include "debug.h"
#include "terminal.h"

static int index = -1;
static std::string search_prefix;
std::string file_location;
std::string temp_file_location;
std::ofstream outfile;
std::ifstream infile;
static std::deque<std::string> history_list;
namespace history {
    std::string display(const std::string& text) {
        // index += indexChange;
        //debug
        debug::show_var(7,history_list.size(),"history size");
        debug::show_var(6,index,"index");

        ansi::move_cursor(ansi::SAVE);
        ansi::beginning_of_line();
        std::cout<<">"<<std::flush;

        size_t cmd_pos = get_cmd_pos();
        size_t prompt_len = 1;
        winsize ws = get_ws();
        ansi::clear_from_cur_pos();
        std::string cmd;



        //display current command
        for (size_t i = 0; i < text.length(); i++) {
            if (i != cmd_pos && (prompt_len + i) % ws.ws_col == 0) {
                ansi::move_line(ansi::DOWN);
            }
            prompt_len += 1;
            cmd+=text[i];
            std::cout << text[i];
        }
        ansi::move_cursor(ansi::LOAD);
        return cmd;
    };
    void clearHistory() {
        index = -1;
        history_list.clear();
    };
    void resetIndex() {
        index = -1;
    };

    //finds the nearest history index matching search_prefix starting at `start` moving by `step` (+1 or -1).
    static std::optional<int> find_match(int start, int step) {
        const int size = static_cast<int>(history_list.size());
        for (int i = start; i >= 0 && i < size; i += step) {
            if (history_list[i].starts_with(search_prefix)) {
                return i;
            }
        }
        return std::nullopt;
    }

    //optional and indexChange is used so that we can track change of index in terminal.cpp file
    //displaying next matching command from history (older)
    std::optional<std::string> next(const std::string& line) {
        if (index == -1) {
            search_prefix = line;
        }
        if (auto match = find_match(index + 1, 1)) {
            index += *match - index;
            return display(history_list[index]);
        }
        return std::nullopt;
    };
    //displaying previous matching command from history (newer)
    std::optional<std::string> previous(const std::string& line) {
        if (index == -1) {
            return std::nullopt;
        }
        if (auto match = find_match(index - 1, -1)) {
            index += *match - index;
            return display(history_list[index]);
        }
        if (index >= 0) {
            index = -1;
            return display(search_prefix);
        }
        return std::nullopt;
    };

    //loads history file to history_list
    void sync_file() {
        char *home = getenv("HOME");
        if (home == nullptr) {
            std::cout << "Can't open file" << std::endl;
        }
        temp_file_location = static_cast<std::string>(home) + "/.config/PigeonCli/saved_history";
        infile.open(temp_file_location.c_str());
        std::string line;
        if (infile.is_open()) {
            while (std::getline(infile, line)) {
                history_list.push_front(line);
            }
        }
        infile.close();
    }

    //saves history_list to file
    void save(const std::string& line){
        debug::show_var(6,index,"index");
        char *home = getenv("HOME");
        if (home == nullptr) {
            std::cout << "Can't open file" << std::endl;
        }
        std::string file_location = static_cast<std::string>(home) + "/.config/PigeonCli/saved_history";
        temp_file_location = static_cast<std::string>(home) + "/.config/PigeonCli/saved_history.tmp";
        std::filesystem::create_directories(std::filesystem::path(file_location).parent_path());


        //sync current file to history_list
        history_list.clear();
        std::ifstream infile(file_location);
        if (infile.is_open()) {
            std::string ln;
            while (getline(infile, ln)) {
                history_list.push_back(ln);
            }
        }
        //push current line
        history_list.push_back(line);
        infile.close();

        //write file
        std::ofstream temp_outfile(temp_file_location, std::ios::trunc);
        for (const auto& cmd : history_list) {
            temp_outfile << cmd << std::endl;
        }
        temp_outfile.close();
        std::filesystem::rename(temp_file_location, file_location);
        // Keep in-memory history_list in newest-first order for next/previous search
        history_list.clear();
        sync_file();
    }
}
