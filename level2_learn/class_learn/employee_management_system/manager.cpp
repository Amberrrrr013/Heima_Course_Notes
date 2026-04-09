/**
 * @file manager.cpp
 * @brief Manager类的实现
 *
 * 本文件包含Manager类方法的实现，包括构造函数、析构函数和重写的虚函数。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#include "manager.h"

/**
 * @brief 默认构造函数
 * @details 使用基类构造函数创建默认值的Manager
 */
Manager::Manager() : Worker() {
    this->m_type = MANAGER;
}

/**
 * @brief 带参数的构造函数
 * @param id 经理编号
 * @param name 经理姓名
 * @param deptId 部门编号
 * @details 使用给定参数初始化Manager，并将职工类型设置为经理
 */
Manager::Manager(int id, std::string name, int deptId) : Worker(id, name, deptId) {
    this->m_type = MANAGER;
}

/**
 * @brief 析构函数
 * @note 虚析构函数确保派生类的正确清理
 */
Manager::~Manager() {
    // 析构函数 - 成员变量自动清理
}

/**
 * @brief 显示经理信息
 * @details 实现Worker类的纯虚函数。
 *          输出经理的编号、姓名、岗位和职责
 *
 * 示例输出：
 *   Employee ID: 2
 *   Name: Jane Smith
 *   Position: Manager
 *   Responsibilities: Complete tasks assigned by the boss and assign work to employees
 */
void Manager::showInfo() const {
    std::cout << "Employee ID: " << this->m_id << std::endl;
    std::cout << "Name: " << this->m_name << std::endl;
    std::cout << "Position: " << getJobTitle() << std::endl;
    std::cout << "Responsibilities: " << getResponsibilities() << std::endl;
    std::cout << "-----------------------------------" << std::endl;
}

/**
 * @brief 获取经理的岗位名称
 * @return 字符串"Manager"表示岗位名称
 */
std::string Manager::getJobTitle() const {
    return "Manager";
}

/**
 * @brief 获取经理的职责
 * @return 描述经理主要职责的字符串
 * @details 经理的职责包括：
 *          1. 完成老板分配的任务
 *          2. 向普通员工分配和委派工作
 */
std::string Manager::getResponsibilities() const {
    return "Complete tasks assigned by the boss and assign work to employees";
}
