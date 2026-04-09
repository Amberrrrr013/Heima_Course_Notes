/**
 * @file employee.h
 * @brief 普通员工类的定义
 *
 * 本文件定义了Employee类，表示公司的普通员工。
 * 普通员工位于公司层级的最底层，向经理汇报工作。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "worker.h"

/**
 * @class Employee
 * @brief 类，表示公司中的普通员工
 *
 * 普通员工位于公司层级的最底层。
 * 他们的主要职责是完成经理分配的任务。
 * 此类继承自Worker基类。
 *
 * @note 普通员工不能分配工作给别人 - 他们只执行任务
 */
class Employee : public Worker {
public:
    /**
     * @brief 默认构造函数
     */
    Employee();

    /**
     * @brief 带参数的构造函数
     * @param id 员工编号
     * @param name 员工姓名
     * @param deptId 部门编号
     */
    Employee(int id, std::string name, int deptId);

    /**
     * @brief 析构函数
     */
    ~Employee();

    /**
     * @brief 显示员工信息
     * @details 显示员工的编号、姓名、岗位（普通员工）和岗位职责
     */
    void showInfo() const override;

    /**
     * @brief 获取员工的岗位名称
     * @return 字符串"Ordinary Employee"表示岗位名称
     */
    std::string getJobTitle() const override;

    /**
     * @brief 获取员工职责
     * @return 描述员工主要职责的字符串
     */
    std::string getResponsibilities() const;
};

#endif // EMPLOYEE_H
