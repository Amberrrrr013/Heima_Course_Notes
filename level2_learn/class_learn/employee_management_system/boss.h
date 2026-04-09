/**
 * @file boss.h
 * @brief 老板类的定义
 *
 * 本文件定义了Boss类，代表公司最高级别的人员。
 * 老板位于公司层级的最顶层，负责公司的整体管理。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#ifndef BOSS_H
#define BOSS_H

#include "worker.h"

/**
 * @class Boss
 * @brief 类，表示公司的老板（所有者/CEO）
 *
 * 老板位于公司层级的最高层。
 * 他们负责公司的整体管理和重大商业决策。
 * 所有经理都向老板汇报。
 *
 * @note 老板拥有最高权力，管理公司的所有事务
 */
class Boss : public Worker {
public:
    /**
     * @brief 默认构造函数
     */
    Boss();

    /**
     * @brief 带参数的构造函数
     * @param id 老板编号
     * @param name 老板姓名
     * @param deptId 部门编号（通常为1，表示公司级别）
     */
    Boss(int id, std::string name, int deptId);

    /**
     * @brief 析构函数
     */
    ~Boss();

    /**
     * @brief 显示老板信息
     * @details 显示老板的编号、姓名、岗位（老板）和职责
     */
    void showInfo() const override;

    /**
     * @brief 获取老板的岗位名称
     * @return 字符串"Boss"表示岗位名称
     */
    std::string getJobTitle() const override;

    /**
     * @brief 获取老板职责
     * @return 描述老板主要职责的字符串
     */
    std::string getResponsibilities() const;
};

#endif // BOSS_H
