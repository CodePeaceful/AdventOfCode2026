#include "../helpers.hpp"

int main() {
    auto mainBoard = getFile();
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto i = 0; i < mainBoard.size(); ++i) {
            for (auto j = 0; j < mainBoard[i].size(); ++j) {
                if (mainBoard[i][j] != '.') {
                    continue;
                }
                int demands = 0;
                int options = 0;
                if (i - 1 >= 0 && (mainBoard[i - 1][j] == '|' || mainBoard[i - 1][j] == 'F' || mainBoard[i - 1][j] == '7')) {
                    ++demands;
                }
                if (i - 1 >= 0 && mainBoard[i - 1][j] == '.') {
                    ++options;
                }
                if (i + 1 < mainBoard.size() && (mainBoard[i + 1][j] == '|' || mainBoard[i + 1][j] == 'J' || mainBoard[i + 1][j] == 'L')) {
                    ++demands;
                }
                if (i + 1 < mainBoard.size() && mainBoard[i + 1][j] == '.') {
                    ++options;
                }
                if (j - 1 >= 0 && (mainBoard[i][j - 1] == '-' || mainBoard[i][j - 1] == 'F' || mainBoard[i][j - 1] == 'L')) {
                    ++demands;
                }
                if (j - 1 >= 0 && mainBoard[i][j - 1] == '.') {
                    ++options;
                }
                if (j + 1 < mainBoard[i].size() && (mainBoard[i][j + 1] == '-' || mainBoard[i][j + 1] == 'J' || mainBoard[i][j + 1] == '7')) {
                    ++demands;
                }
                if (j + 1 < mainBoard[i].size() && mainBoard[i][j + 1] == '.') {
                    ++options;
                }

                bool up, down, left, right = false;
                if (demands == 2) {
                    up = i - 1 >= 0 && (mainBoard[i - 1][j] == '|' || mainBoard[i - 1][j] == 'F' || mainBoard[i - 1][j] == '7');
                    down = i + 1 < mainBoard.size() && (mainBoard[i + 1][j] == '|' || mainBoard[i + 1][j] == 'J' || mainBoard[i + 1][j] == 'L');
                    left = j - 1 >= 0 && (mainBoard[i][j - 1] == '-' || mainBoard[i][j - 1] == 'F' || mainBoard[i][j - 1] == 'L');
                    right = j + 1 < mainBoard[i].size() && (mainBoard[i][j + 1] == '-' || mainBoard[i][j + 1] == 'J' || mainBoard[i][j + 1] == '7');
                    if (up && down) {
                        mainBoard[i][j] = '|';
                    }
                    if (up && left) {
                        mainBoard[i][j] = 'J';
                    }
                    if (up && right) {
                        mainBoard[i][j] = 'L';
                    }
                    if (down && left) {
                        mainBoard[i][j] = '7';
                    }
                    if (down && right) {
                        mainBoard[i][j] = 'F';
                    }
                    if (left && right) {
                        mainBoard[i][j] = '-';
                    }
                    changed = true;
                    continue;
                }
                if (options + demands == 2) {
                    up = i - 1 >= 0 && (mainBoard[i - 1][j] == '|' || mainBoard[i - 1][j] == 'F' || mainBoard[i - 1][j] == '7' || mainBoard[i - 1][j] == '.');
                    down = i + 1 < mainBoard.size() && (mainBoard[i + 1][j] == '|' || mainBoard[i + 1][j] == 'J' || mainBoard[i + 1][j] == 'L' || mainBoard[i + 1][j] == '.');
                    left = j - 1 >= 0 && (mainBoard[i][j - 1] == '-' || mainBoard[i][j - 1] == 'F' || mainBoard[i][j - 1] == 'L' || mainBoard[i][j - 1] == '.');
                    right = j + 1 < mainBoard[i].size() && (mainBoard[i][j + 1] == '-' || mainBoard[i][j + 1] == 'J' || mainBoard[i][j + 1] == '7' || mainBoard[i][j + 1] == '.');
                    if (up && down) {
                        mainBoard[i][j] = '|';
                    }
                    if (up && left) {
                        mainBoard[i][j] = 'J';
                    }
                    if (up && right) {
                        mainBoard[i][j] = 'L';
                    }
                    if (down && left) {
                        mainBoard[i][j] = '7';
                    }
                    if (down && right) {
                        mainBoard[i][j] = 'F';
                    }
                    if (left && right) {
                        mainBoard[i][j] = '-';
                    }
                    changed = true;
                }
            }
        }
    }
    std::size_t time = 0;
    for (auto i = 0; i < mainBoard.size(); ++i) {
        for (auto j = 0; j < mainBoard[i].size(); ++j) {
            switch (mainBoard[i][j]) {
            case '|':
                time += (1 + i + 1000 * j) * 2;
                break;
            case 'J':
                time += (1 + i + 1000 * j) * 13;
                break;
            case 'L':
                time += (1 + i + 1000 * j) * 11;
                break;
            case '7':
                time += (1 + i + 1000 * j) * 7;
                break;
            case 'F':
                time += (1 + i + 1000 * j) * 5;
                break;
            case '-':
                time += (1 + i + 1000 * j) * 3;
                break;
            default:
                break;
            }
        }
    }

    std::println("task 1: {}", time);
    for (const auto& line : mainBoard)
        std::println("{}", line);

}