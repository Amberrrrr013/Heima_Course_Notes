/**
 * @file main.cpp
 * @brief 职工管理系统的主入口点
 *
 * 本文件包含运行职工管理系统的主函数。
 * 它提供了一个菜单驱动的界面来管理职工，功能包括：
 * - 添加、显示、删除、修改和查找职工
 * - 按不同条件对职工排序
 * - 清空所有职工（rm -rf功能）
 * - 保存和加载文件数据
 *
 * 职工层级：
 * - 老板：管理公司所有事务
 * - 经理：完成老板的任务并分配给员工
 * - 普通员工：完成经理分配的任务
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#include <iostream>
#include <limits>
#include "employeeManager.h"

/**
 * @brief 显示程序标题
 * @details 显示程序标题和简要介绍
 */
void displayHeader() {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "     Employee Management System         \n";
    std::cout << "========================================\n";
    std::cout << "Welcome to the Employee Management System!\n";
    std::cout << "\n";
    std::cout << "Employee Types:\n";
    std::cout << "  - Boss: Manages all company affairs\n";
    std::cout << "  - Manager: Completes boss's tasks and delegates to employees\n";
    std::cout << "  - Ordinary Employee: Completes tasks assigned by manager\n";
    std::cout << "\n";
}

/**
 * @brief 处理主菜单选项
 * @param choice 用户的菜单选择
 * @param manager EmployeeManager对象的引用
 */
void handleMenuChoice(int choice, EmployeeManager& manager) {
    switch (choice) {
        case 1: {
            // 添加职工
            system("cls"); // 清屏（Windows）
            manager.addEmployee();
            break;
        }
        case 2: {
            // 显示所有职工
            system("cls");
            manager.showAllEmployees();
            break;
        }
        case 3: {
            // 删除职工
            system("cls");
            if (manager.isEmpty()) {
                std::cout << "No employees to delete.\n";
            } else {
                int id;
                std::cout << "Enter the employee ID to delete: ";
                std::cin >> id;
                manager.deleteEmployee(id);
            }
            break;
        }
        case 4: {
            // 修改职工
            system("cls");
            if (manager.isEmpty()) {
                std::cout << "No employees to modify.\n";
            } else {
                int id;
                std::cout << "Enter the employee ID to modify: ";
                std::cin >> id;
                manager.modifyEmployee(id);
            }
            break;
        }
        case 5: {
            // 查找职工
            system("cls");
            manager.searchEmployee();
            break;
        }
        case 6: {
            // 排序职工
            system("cls");
            manager.showSortMenu();
            break;
        }
        case 7: {
            // 清空所有职工（rm -rf功能）
            system("cls");
            manager.clearAllEmployees();
            break;
        }
        case 8: {
            // 保存到文件
            system("cls");
            manager.saveToFile();
            break;
        }
        case 9: {
            // 从文件加载
            system("cls");
            manager.loadFromFile();
            break;
        }
        case 0: {
            // 退出系统
            manager.exitSystem();
            break;
        }
        default: {
            std::cout << "Invalid choice. Please enter a number between 0 and 9.\n";
        }
    }
}

/**
 * @brief 主函数 - 程序的入口点
 * @return 成功执行返回0
 */
int main() {
    // 显示程序标题
    displayHeader();

    // 创建employee manager对象
    EmployeeManager manager;

    // 主程序循环
    while (true) {
        // 显示菜单并获取用户选择
        manager.showMenu();

        int choice;
        std::cin >> choice;

        // 验证输入
        while (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number: ";
            std::cin >> choice;
        }

        // 处理用户的选择
        handleMenuChoice(choice, manager);

        // 如果不是退出，则暂停（让用户看到结果）
        if (choice != 0) {
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
            system("cls"); // 清屏以便显示下一个菜单
        }
    }

    return 0;
}
