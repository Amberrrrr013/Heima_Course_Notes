/**
 * @file manager.h
 * @brief 经理类的定义
 *
 * 本文件定义了Manager类，表示公司的经理。
 * 经理位于公司层级的中间层，向老板汇报并管理普通员工。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#ifndef MANAGER_H
#define MANAGER_H

#include "worker.h"

/**
 * @class Manager
 * @brief 类，表示公司中的经理
 *
 * 经理位于公司层级的中间层。
 * 他们向老板汇报，负责监督和协调普通员工的工作。
 *
 * @note 经理完成老板分配的任务，并将工作分配给员工
 */
class Manager : public Worker {
public:
    /**
     * @brief 默认构造函数
     */
    Manager();

    /**
     * @brief 带参数的构造函数
     * @param id 经理编号
     * @param name 经理姓名
     * @param deptId 部门编号
     */
    Manager(int id, std::string name, int deptId);

    /**
     * @brief 析构函数
     */
    ~Manager();

    /**
     * @brief 显示经理信息
     * @details 显示经理的编号、姓名、岗位（经理）和职责
     */
    void showInfo() const override;

    /**
     * @brief 获取经理的岗位名称
     * @return 字符串"Manager"表示岗位名称
     */
    std::string getJobTitle() const override;

    /**
     * @brief 获取经理职责
     * @return 描述经理主要职责的字符串
     */
    std::string getResponsibilities() const;
};

#endif // MANAGER_H
