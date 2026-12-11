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
std::string file_location;
std::string temp_file_location;
std::ofstream outfile;
std::ifstream infile;
static std::deque<std::string> history_list;
namespace history {
    std::string display(int indexChange) {
        index += indexChange;
        debug::show_var(7,history_list.size(),"history size");
        debug::show_var(6,index,"index");
        ansi::move_cursor(ansi::SAVE);
        ansi::beginning_of_line();
        std::cout<<">"<<std::flush;
        history_list.clear();
        sync_file();

        size_t cmd_pos = get_cmd_pos();
        size_t prompt_len = 1;
        winsize ws = get_ws();
        ansi::clear_from_cur_pos();
        std::string cmd;
        for (size_t i = 0; i < history_list[index].length(); i++) {
            if (i != cmd_pos && (prompt_len + i) % ws.ws_col == 0) {
                ansi::move_line(ansi::DOWN);
            }
            prompt_len += 1;
            cmd+=history_list[index][i];
            std::cout << history_list[index][i];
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
    std::optional<std::string> next() {
        if (index < static_cast<int>(history_list.size()) -1) {
            return display(1);
        }
        return std::nullopt;
    };
    std::optional<std::string> previous() {
        if (index >= 1) {
            return display(-1);
        }
        return std::nullopt;
    };

    void sync_file() {
        //loading file to map
        char *home = getenv("HOME");
        if (home == nullptr) {
            std::cout << "Can't open file" << std::endl;
        }
        temp_file_location = static_cast<std::string>(home) + "/.config/PigeonCli/saved_history";
        infile.open(temp_file_location.c_str());
        std::string line;
        if (infile.is_open()) {
            // history_list.push_front("TESTOWY TEKST");
            while (std::getline(infile, line)) {
                history_list.push_front(line);
            }
        }
        infile.close();
    }

    void save(const std::string& line){
        // history_list.pop_front();
        debug::show_var(6,index,"index");
        char *home = getenv("HOME");
        if (home == nullptr) {
            std::cout << "Can't open file" << std::endl;
        }
        std::string file_location = static_cast<std::string>(home) + "/.config/PigeonCli/saved_history";
        temp_file_location = static_cast<std::string>(home) + "/.config/PigeonCli/saved_history.tmp";
        std::filesystem::create_directories(std::filesystem::path(file_location).parent_path());

        history_list.clear();
        std::ifstream infile(file_location);
        if (infile.is_open()) {
            std::string ln;
            while (getline(infile, ln)) {
                history_list.push_back(ln);
            }
        }
        history_list.push_back(line);
        infile.close();

        std::ofstream temp_outfile(temp_file_location, std::ios::trunc);
        for (const auto& cmd : history_list) {
            temp_outfile << cmd << std::endl;
        }
        temp_outfile.close();
        std::filesystem::rename(temp_file_location, file_location);
    }

    //initial sync file -> memory
    // void save(){
    //     // history_list.pop_front();
    //     char *home = getenv("HOME");
    //     if (home == nullptr) {
    //         std::cout << "Can't open file" << std::endl;
    //     }
    //     std::string file_location = static_cast<std::string>(home) + "/.config/PigeonCli/saved_history";
    //     temp_file_location = static_cast<std::string>(home) + "/.config/PigeonCli/saved_history.tmp";
    //     std::filesystem::create_directories(std::filesystem::path(file_location).parent_path());
    //
    //     history_list.clear();
    //     std::ifstream infile(file_location);
    //     if (infile.is_open()) {
    //         std::string ln;
    //         while (getline(infile, ln)) {
    //             history_list.push_back(ln);
    //         }
    //     }
    //     infile.close();
    //
    //     std::ofstream temp_outfile(temp_file_location, std::ios::trunc);
    //     for (const auto& cmd : history_list) {
    //         temp_outfile << cmd << std::endl;
    //     }
    //     temp_outfile.close();
    //     std::filesystem::rename(temp_file_location, file_location);
    // }
}
