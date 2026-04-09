/**
 * @file worker.cpp
 * @brief Worker抽象类的实现
 *
 * 本文件包含Worker类方法的实现，包括构造函数、析构函数和getter/setter函数。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#include "worker.h"

/**
 * @brief 默认构造函数
 * @details 使用默认值初始化Worker：
 *          编号 = 0, 姓名 = "", 部门编号 = 0, 类型 = 普通员工
 */
Worker::Worker() {
    this->m_id = 0;
    this->m_name = "";
    this->m_deptId = 0;
    this->m_type = ORDINARY_EMPLOYEE;
}

/**
 * @brief 带参数的构造函数
 * @param id 职工编号
 * @param name 职工姓名
 * @param deptId 部门编号
 */
Worker::Worker(int id, std::string name, int deptId) {
    this->m_id = id;
    this->m_name = name;
    this->m_deptId = deptId;
    this->m_type = ORDINARY_EMPLOYEE; // 默认类型，派生类会设置自己的类型
}

/**
 * @brief 虚析构函数
 * @note 虚析构函数确保当通过基类指针删除派生类对象时，
 *       先调用派生类的析构函数，然后调用基类的析构函数。
 */
Worker::~Worker() {
    // 基类析构函数 - 派生类的析构函数会自动调用
}

/**
 * @brief 获取职工类型
 * @return 表示职工类型的WorkerType枚举值
 */
WorkerType Worker::getWorkerType() const {
    return this->m_type;
}

/**
 * @brief 设置职工编号
 * @param id 新的职工编号
 */
void Worker::setId(int id) {
    this->m_id = id;
}

/**
 * @brief 获取职工编号
 * @return 当前职工编号
 */
int Worker::getId() const {
    return this->m_id;
}

/**
 * @brief 设置职工姓名
 * @param name 新的职工姓名
 */
void Worker::setName(std::string name) {
    this->m_name = name;
}

/**
 * @brief 获取职工姓名
 * @return 当前职工姓名
 */
std::string Worker::getName() const {
    return this->m_name;
}

/**
 * @brief 设置部门编号
 * @param deptId 新的部门编号
 */
void Worker::setDeptId(int deptId) {
    this->m_deptId = deptId;
}

/**
 * @brief 获取部门编号
 * @return 当前部门编号
 */
int Worker::getDeptId() const {
    return this->m_deptId;
}
