#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

class Task {
private:
    std::string description;
    bool completed;

public:
    Task(const std::string& desc) : description(desc), completed(false) {}

    void markComplete() { completed = true; }

    bool isComplete() const { return completed; }

    std::string getDescription() const { return description; }

    void display() const {
        std::cout << (completed ? "[〇] " : "[ ] ") << description << std::endl;
    }
};

class TaskManager {
private:
    std::vector<Task> tasks;

public:
    void addTask(const std::string& desc) {
        tasks.emplace_back(desc);
    }

    void showTasks() const {
        if (tasks.empty()) {
            std::cout << "タスクは登録されていません。" << std::endl;
            return;
        }

        std::cout << "\nタスクリスト：" << std::endl;
        int index = 1;
        for (auto it = tasks.begin(); it != tasks.end(); ++it) {
            std::cout << index++ << ". ";
            it->display();
        }
    }

    void markTaskComplete(int index) {
        if (index > 0 && index <= static_cast<int>(tasks.size())) {
            tasks[index - 1].markComplete();
            std::cout << "タスクを完了にしました。" << std::endl;
        }
        else {
            std::cout << "無効な番号です。" << std::endl;
        }
    }

    void deleteTask(int index) {
        if (index > 0 && index <= static_cast<int>(tasks.size())) {
            tasks.erase(tasks.begin() + (index - 1));
            std::cout << "タスクを削除しました。" << std::endl;
        }
        else {
            std::cout << "無効な番号です。" << std::endl;
        }
    }
};

int main() {
    TaskManager manager;
    int choice;

    while (true) {
        std::cout << "\n=== TODO管理アプリ ===" << std::endl;
        std::cout << "1. タスクを追加" << std::endl;
        std::cout << "2. タスクを表示" << std::endl;
        std::cout << "3. タスクを完了にする" << std::endl;
        std::cout << "4. タスクを削除" << std::endl;
        std::cout << "5. 終了" << std::endl;
        std::cout << "選択してください: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cin.ignore();
            std::string desc;
            std::cout << "タスク内容: ";
            std::getline(std::cin, desc);
            manager.addTask(desc);
        }
        else if (choice == 2) {
            manager.showTasks();
        }
        else if (choice == 3) {
            int num;
            std::cout << "完了にするタスク番号: ";
            std::cin >> num;
            manager.markTaskComplete(num);
        }
        else if (choice == 4) {
            int num;
            std::cout << "削除するタスク番号: ";
            std::cin >> num;
            manager.deleteTask(num);
        }
        else if (choice == 5) {
            std::cout << "終了します。" << std::endl;
            break;
        }
        else {
            std::cout << "無効な選択です。" << std::endl;
        }
    }

    return 0;
}
