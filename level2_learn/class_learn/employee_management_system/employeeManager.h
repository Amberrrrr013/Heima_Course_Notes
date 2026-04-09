/**
 * @file employeeManager.h
 * @brief 职工管理系统类的定义
 *
 * 本文件定义了EmployeeManager类，这是职工管理系统的核心组件。提供以下功能：
 * - 添加职工
 * - 显示职工
 * - 删除职工
 * - 修改职工信息
 * - 查找职工
 * - 排序职工
 * - 清空所有职工
 * - 保存/加载数据到/从文件
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#ifndef EMPLOYEEMANAGER_H
#define EMPLOYEEMANAGER_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "worker.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"

#define FILENAME "employeeData.txt"  ///< 数据持久化的默认文件名

/**
 * @enum SortCriteria
 * @brief 枚举类型，表示职工的不同排序标准
 */
enum SortCriteria {
    SORT_BY_ID = 1,      ///< 按职工编号排序
    SORT_BY_NAME = 2,    ///< 按职工姓名排序
    SORT_BY_DEPT = 3    ///< 按部门编号排序
};

/**
 * @enum SortOrder
 * @brief 枚举类型，表示排序顺序（升序或降序）
 */
enum SortOrder {
    ASCENDING = 1,   ///< 升序
    DESCENDING = 0  ///< 降序
};

/**
 * @class EmployeeManager
 * @brief 管理公司所有职工的类
 *
 * 本类提供了一个全面的职工管理系统，具有增删改查（CRUD）操作、
 * 搜索、排序和基于文件的数据持久化功能。
 *
 * @note 此类管理Worker指针的动态数组，并负责正确的内存管理
 */
class EmployeeManager {
public:
    /**
     * @brief Default constructor
     * @details Initializes the employee array with default values
     */
    EmployeeManager();

    /**
     * @brief Destructor
     * @details Frees all allocated memory for employee objects
     */
    ~EmployeeManager();

    // ============== 菜单功能 ==============

    /**
     * @brief 显示主菜单
     * @details 显示所有可用选项的主菜单
     */
    void showMenu();

    /**
     * @brief 退出系统
     * @details 退出前提示用户确认
     */
    void exitSystem();

    // ============== 增删改查操作 ==============

    /**
     * @brief 添加新职工
     * @details 允许用户添加任何类型（普通员工、经理、老板）的职工
     *          每个新职工被分配一个唯一的编号
     */
    void addEmployee();

    /**
     * @brief 显示所有职工
     * @details 显示系统中所有职工的信息
     */
    void showAllEmployees();

    /**
     * @brief 删除职工
     * @param id 要删除的职工编号
     * @return 如果删除成功返回true，否则返回false
     * @details 根据编号从系统中移除职工
     */
    bool deleteEmployee(int id);

    /**
     * @brief 修改职工信息
     * @param id 要修改的职工编号
     * @return 如果修改成功返回true，否则返回false
     * @details 允许更新职工的姓名和部门
     */
    bool modifyEmployee(int id);

    // ============== 查找功能 ==============

    /**
     * @brief 按编号查找职工
     * @param id 要查找的职工编号
     * @return 找到的职工指针，如果未找到则返回nullptr
     */
    Worker* findEmployeeById(int id);

    /**
     * @brief 按姓名查找职工
     * @param name 要查找的职工姓名
     * @return 找到的职工指针，如果未找到则返回nullptr
     * @details 如果多个职工同名，返回找到的第一个
     */
    Worker* findEmployeeByName(std::string name);

    /**
     * @brief 按部门查找职工
     * @param deptId 要查找的部门编号
     * @return 指定部门职工指针的向量
     */
    std::vector<Worker*> findEmployeesByDept(int deptId);

    /**
     * @brief 按类型查找职工
     * @param type 要查找的职工类型
     * @return 指定类型职工指针的向量
     */
    std::vector<Worker*> findEmployeesByType(WorkerType type);

    /**
     * @brief 综合查找职工功能
     * @details 提供按不同条件查找的子菜单
     */
    void searchEmployee();

    // ============== 排序功能 ==============

    /**
     * @brief 对职工排序
     * @param criteria 排序标准（按编号、姓名或部门）
     * @param order 排序顺序（升序或降序）
     * @details 根据指定标准对内部职工数组进行排序
     */
    void sortEmployees(SortCriteria criteria, SortOrder order);

    /**
     * @brief 显示排序选项菜单
     * @details 提供选择排序标准和顺序的子菜单
     */
    void showSortMenu();

    // ============== 文件操作 ==============

    /**
     * @brief 保存职工数据到文件
     * @param filename 要保存数据的文件名（如果不指定则使用默认值）
     * @return 如果保存成功返回true，否则返回false
     * @details 将所有职工数据以CSV格式保存到文本文件
     */
    bool saveToFile(std::string filename = FILENAME);

    /**
     * @brief 从文件加载职工数据
     * @param filename 要加载数据的文件名（如果不指定则使用默认值）
     * @return 如果加载成功返回true，否则返回false
     * @details 从文本文件加载职工数据并重建职工对象
     */
    bool loadFromFile(std::string filename = FILENAME);

    /**
     * @brief 检查是否有未保存的数据
     * @return 如果有未保存数据返回true，否则返回false
     */
    bool hasUnsavedData() const;

    /**
     * @brief 标记数据已保存
     */
    void markDataAsSaved();

    // ============== 工具函数 ==============

    /**
     * @brief 清空所有职工（相当于rm -rf）
     * @details 从系统中移除所有职工并释放内存
     * @note 此操作不可逆 - 请谨慎使用！
     */
    void clearAllEmployees();

    /**
     * @brief 获取职工总数
     * @return 系统中当前职工的数量
     */
    int getEmployeeCount() const;

    /**
     * @brief 检查系统是否为空
     * @return 如果没有职工返回true，否则返回false
     */
    bool isEmpty() const;

    /**
     * @brief 生成新的唯一职工编号
     * @return 可以分配给职工的新唯一编号
     * @details 扫描现有职工找到最大编号并返回max + 1
     */
    int generateNewId();

private:
    std::vector<Worker*> m_employeeArray;  ///< 存储职工指针的动态数组
    bool m_unsavedChanges;                  ///< 跟踪未保存更改的标志

    /**
     * @brief 初始化职工管理系统
     * @details 设置初始状态并尝试从文件加载数据
     */
    void init();

    /**
     * @brief 获取职工类型的字符串表示
     * @param type WorkerType枚举值
     * @return 职工类型的字符串表示
     */
    std::string getWorkerTypeString(WorkerType type) const;

    /**
     * @brief 将字符串转换为WorkerType
     * @param typeStr 职工类型的字符串表示
     * @return WorkerType枚举值
     */
    WorkerType getWorkerTypeFromString(const std::string& typeStr) const;
};

#endif // EMPLOYEEMANAGER_H
