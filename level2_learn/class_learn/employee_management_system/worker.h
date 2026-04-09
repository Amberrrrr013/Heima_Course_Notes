/**
 * @file worker.h
 * @brief 职工管理系统的抽象基类
 *
 * 本文件定义了Worker类，作为所有职工类型（普通员工、经理、老板）的基类。
 * 它声明了所有派生类必须实现的公共接口。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#ifndef WORKER_H
#define WORKER_H

#include <string>
#include <iostream>

/**
 * @enum WorkerType
 * @brief 枚举类型，表示系统中不同类型的职工
 */
enum WorkerType {
    ORDINARY_EMPLOYEE = 1,  ///< 普通员工类型
    MANAGER = 2,            ///< 经理类型
    BOSS = 3                ///< 老板类型
};

/**
 * @class Worker
 * @brief 抽象基类，表示公司中的通用职工
 *
 * 本类定义了所有职工共享的公共属性和行为。
 * 这是一个抽象类，不能直接实例化。派生类必须实现所有纯虚函数。
 *
 * @note 每个职工拥有：编号、姓名、部门编号、岗位类型
 */
class Worker {
public:
    /**
     * @brief 默认构造函数
     */
    Worker();

    /**
     * @brief 带参数的构造函数
     * @param id 职工编号
     * @param name 职工姓名
     * @param deptId 部门编号
     */
    Worker(int id, std::string name, int deptId);

    /**
     * @brief 虚析构函数
     * @note 虚析构函数确保通过基类指针删除对象时能正确清理
     */
    virtual ~Worker();

    /**
     * @brief 显示职工信息
     * @note 纯虚函数 - 派生类必须实现
     * @details 显示职工的编号、姓名、部门和岗位职责
     */
    virtual void showInfo() const = 0;

    /**
     * @brief 获取职工岗位名称
     * @note 纯虚函数 - 派生类必须实现
     * @return 表示职工岗位的字符串
     */
    virtual std::string getJobTitle() const = 0;

    /**
     * @brief 获取职工类型
     * @return WorkerType枚举值
     */
    WorkerType getWorkerType() const;

    /**
     * @brief 设置职工编号
     * @param id 新的职工编号
     */
    void setId(int id);

    /**
     * @brief 获取职工编号
     * @return 当前职工编号
     */
    int getId() const;

    /**
     * @brief 设置职工姓名
     * @param name 新的职工姓名
     */
    void setName(std::string name);

    /**
     * @brief 获取职工姓名
     * @return 当前职工姓名
     */
    std::string getName() const;

    /**
     * @brief 设置部门编号
     * @param deptId 新的部门编号
     */
    void setDeptId(int deptId);

    /**
     * @brief 获取部门编号
     * @return 当前部门编号
     */
    int getDeptId() const;

protected:
    int m_id;           ///< 职工编号
    std::string m_name; ///< 职工姓名
    int m_deptId;       ///< 部门编号
    WorkerType m_type;  ///< 职工类型（员工、经理、老板）
};

#endif // WORKER_H
