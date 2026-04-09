/**
 * @file boss.cpp
 * @brief Boss类的实现
 *
 * 本文件包含Boss类方法的实现，包括构造函数、析构函数和重写的虚函数。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#include "boss.h"

/**
 * @brief 默认构造函数
 * @details 使用基类构造函数创建默认值的Boss
 */
Boss::Boss() : Worker() {
    this->m_type = BOSS;
}

/**
 * @brief 带参数的构造函数
 * @param id 老板编号
 * @param name 老板姓名
 * @param deptId 部门编号
 * @details 使用给定参数初始化Boss，并将职工类型设置为老板
 */
Boss::Boss(int id, std::string name, int deptId) : Worker(id, name, deptId) {
    this->m_type = BOSS;
}

/**
 * @brief 析构函数
 * @note 虚析构函数确保派生类的正确清理
 */
Boss::~Boss() {
    // 析构函数 - 成员变量自动清理
}

/**
 * @brief 显示老板信息
 * @details 实现Worker类的纯虚函数。
 *          输出老板的编号、姓名、岗位和职责
 *
 * 示例输出：
 *   Employee ID: 100
 *   Name: CEO Name
 *   Position: Boss
 *   Responsibilities: Manage all company affairs
 */
void Boss::showInfo() const {
    std::cout << "Employee ID: " << this->m_id << std::endl;
    std::cout << "Name: " << this->m_name << std::endl;
    std::cout << "Position: " << getJobTitle() << std::endl;
    std::cout << "Responsibilities: " << getResponsibilities() << std::endl;
    std::cout << "-----------------------------------" << std::endl;
}

/**
 * @brief 获取老板的岗位名称
 * @return 字符串"Boss"表示岗位名称
 */
std::string Boss::getJobTitle() const {
    return "Boss";
}

/**
 * @brief 获取老板的职责
 * @return 描述老板主要职责的字符串
 * @details 老板的职责包括管理公司所有事务、做出战略决策和监督整个组织
 */
std::string Boss::getResponsibilities() const {
    return "Manage all company affairs";
}
