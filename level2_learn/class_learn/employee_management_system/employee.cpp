/**
 * @file employee.cpp
 * @brief Employee类的实现
 *
 * 本文件包含Employee类方法的实现，包括构造函数、析构函数和重写的虚函数。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#include "employee.h"

/**
 * @brief 默认构造函数
 * @details 使用基类构造函数创建默认值的Employee
 */
Employee::Employee() : Worker() {
    this->m_type = ORDINARY_EMPLOYEE;
}

/**
 * @brief 带参数的构造函数
 * @param id 员工编号
 * @param name 员工姓名
 * @param deptId 部门编号
 * @details 使用给定参数初始化Employee，并将职工类型设置为普通员工
 */
Employee::Employee(int id, std::string name, int deptId) : Worker(id, name, deptId) {
    this->m_type = ORDINARY_EMPLOYEE;
}

/**
 * @brief 析构函数
 * @note 虚析构函数确保派生类的正确清理
 */
Employee::~Employee() {
    // 析构函数 - 成员变量自动清理
}

/**
 * @brief 显示员工信息
 * @details 实现Worker类的纯虚函数。
 *          输出员工的编号、姓名、岗位和职责
 *
 * 示例输出：
 *   Employee ID: 1
 *   Name: John Doe
 *   Position: Ordinary Employee
 *   Responsibilities: Complete tasks assigned by the manager
 */
void Employee::showInfo() const {
    std::cout << "Employee ID: " << this->m_id << std::endl;
    std::cout << "Name: " << this->m_name << std::endl;
    std::cout << "Position: " << getJobTitle() << std::endl;
    std::cout << "Responsibilities: " << getResponsibilities() << std::endl;
    std::cout << "-----------------------------------" << std::endl;
}

/**
 * @brief 获取员工的岗位名称
 * @return 字符串"Ordinary Employee"表示岗位名称
 */
std::string Employee::getJobTitle() const {
    return "Ordinary Employee";
}

/**
 * @brief 获取员工的职责
 * @return 描述员工主要职责的字符串
 * @details 普通员工的主要职责是完成经理分配的任务
 */
std::string Employee::getResponsibilities() const {
    return "Complete tasks assigned by the manager";
}
