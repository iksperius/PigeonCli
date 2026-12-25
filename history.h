//
// Created by kacper on 11/10/26.
//

#ifndef PIGEONCLI_HISTORY_H
#define PIGEONCLI_HISTORY_H
#include <optional>
#include <string>

namespace history {
    std::string display(const std::string& text);
    void clearHistory();
    void resetIndex();
    std::optional<std::string> next(const std::string& line);
    std::optional<std::string> previous(const std::string& line);
    void open_write();
    void close();
    void save_file();
    void save(const std::string& line);
    void sync_file();
}


#endif //PIGEONCLI_HISTORY_H
