/**
 * @file employeeManager.cpp
 * @brief EmployeeManager类的实现
 *
 * 本文件包含EmployeeManager类所有方法的实现，包括增删改查操作、搜索、排序和文件持久化函数。
 *
 * @author C++ Learner
 * @date 2026-03-31
 */

#include "employeeManager.h"
#include <algorithm>
#include <limits>

/**
 * @brief 默认构造函数
 * @details 初始化职工数组并尝试从文件加载数据
 */
EmployeeManager::EmployeeManager() : m_unsavedChanges(false) {
    init();
}

/**
 * @brief 初始化职工管理系统
 * @details 设置初始状态并尝试从文件加载数据
 */
void EmployeeManager::init() {
    // 尝试从文件加载现有数据
    if (!loadFromFile()) {
        // 如果文件不存在或加载失败，则从空系统开始
        std::cout << "No existing data found. Starting with empty system.\n";
    }
}

/**
 * @brief 析构函数
 * @details 释放所有已分配职工对象的内存
 */
EmployeeManager::~EmployeeManager() {
    // 释放每个职工对象的内存
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        if (m_employeeArray[i] != nullptr) {
            delete m_employeeArray[i];
            m_employeeArray[i] = nullptr;
        }
    }
    m_employeeArray.clear();
}

// ============== 菜单功能 ==============

/**
 * @brief 显示主菜单
 * @details 显示职工管理系统的所有可用选项
 */
void EmployeeManager::showMenu() {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "    Employee Management System Menu     \n";
    std::cout << "========================================\n";
    std::cout << "  1. Add Employee                       \n";
    std::cout << "  2. Show All Employees                 \n";
    std::cout << "  3. Delete Employee                    \n";
    std::cout << "  4. Modify Employee                    \n";
    std::cout << "  5. Search Employee                    \n";
    std::cout << "  6. Sort Employees                     \n";
    std::cout << "  7. Clear All Employees (rm -rf)       \n";
    std::cout << "  8. Save Data to File                  \n";
    std::cout << "  9. Load Data from File                \n";
    std::cout << "  0. Exit System                        \n";
    std::cout << "========================================\n";
    std::cout << "Please enter your choice (0-9): ";
}

/**
 * @brief 退出系统
 * @details 退出前提示用户确认并处理未保存数据警告
 */
void EmployeeManager::exitSystem() {
    std::cout << "\n========================================\n";
    std::cout << "            Exit System                 \n";
    std::cout << "========================================\n";

    // 检查是否有未保存的更改
    if (hasUnsavedData()) {
        char saveChoice;
        std::cout << "WARNING: You have unsaved changes!\n";
        std::cout << "Do you want to save before exiting? (y/n): ";
        std::cin >> saveChoice;

        if (saveChoice == 'y' || saveChoice == 'Y') {
            if (saveToFile()) {
                std::cout << "Data saved successfully!\n";
            } else {
                std::cout << "Failed to save data. Exit anyway? (y/n): ";
                std::cin >> saveChoice;
                if (saveChoice != 'y' && saveChoice != 'Y') {
                    return; // 取消退出
                }
            }
        }
    }

    std::cout << "Thank you for using Employee Management System!\n";
    std::cout << "Goodbye!\n";
    std::cout << "========================================\n";
    exit(0);
}

// ============== 增删改查操作 ==============

/**
 * @brief 添加新职工
 * @details 提示用户选择职工类型并输入详情，然后创建相应的worker对象
 */
void EmployeeManager::addEmployee() {
    std::cout << "\n========================================\n";
    std::cout << "           Add New Employee             \n";
    std::cout << "========================================\n";

    int choice;
    std::cout << "Select employee type:\n";
    std::cout << "  1. Ordinary Employee\n";
    std::cout << "  2. Manager\n";
    std::cout << "  3. Boss\n";
    std::cout << "Enter choice (1-3): ";
    std::cin >> choice;

    // 验证输入
    while (choice < 1 || choice > 3) {
        std::cout << "Invalid choice. Please enter 1-3: ";
        std::cin >> choice;
    }

    // 获取基本职工信息
    int id = generateNewId();
    std::string name;
    int deptId;

    std::cout << "Enter employee name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, name);

    std::cout << "Enter department ID: ";
    std::cin >> deptId;

    // 根据选择创建相应的worker对象
    Worker* newWorker = nullptr;

    switch (choice) {
        case 1:
            newWorker = new Employee(id, name, deptId);
            break;
        case 2:
            newWorker = new Manager(id, name, deptId);
            break;
        case 3:
            newWorker = new Boss(id, name, deptId);
            break;
    }

    // 添加到数组
    m_employeeArray.push_back(newWorker);
    m_unsavedChanges = true;

    std::cout << "------------------------------------------\n";
    std::cout << "Employee added successfully!\n";
    newWorker->showInfo();
    std::cout << "------------------------------------------\n";
}

/**
 * @brief 显示所有职工
 * @details 显示系统中所有职工的信息
 */
void EmployeeManager::showAllEmployees() {
    std::cout << "\n========================================\n";
    std::cout << "         All Employees List             \n";
    std::cout << "========================================\n";

    if (isEmpty()) {
        std::cout << "No employees in the system.\n";
        return;
    }

    std::cout << "Total employees: " << getEmployeeCount() << "\n";
    std::cout << "------------------------------------------\n";

    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        m_employeeArray[i]->showInfo();
    }
}

/**
 * @brief 删除职工
 * @param id 要删除的职工编号
 * @return 如果删除成功返回true，否则返回false
 */
bool EmployeeManager::deleteEmployee(int id) {
    if (isEmpty()) {
        std::cout << "No employees in the system.\n";
        return false;
    }

    // 查找职工
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        if (m_employeeArray[i]->getId() == id) {
            std::string name = m_employeeArray[i]->getName();

            // 删除并从数组中移除
            delete m_employeeArray[i];
            m_employeeArray.erase(m_employeeArray.begin() + i);
            m_unsavedChanges = true;

            std::cout << "Employee '" << name << "' (ID: " << id << ") has been deleted.\n";
            return true;
        }
    }

    std::cout << "Employee with ID " << id << " not found.\n";
    return false;
}

/**
 * @brief 修改职工信息
 * @param id 要修改的职工编号
 * @return 如果修改成功返回true，否则返回false
 */
bool EmployeeManager::modifyEmployee(int id) {
    if (isEmpty()) {
        std::cout << "No employees in the system.\n";
        return false;
    }

    // 查找职工
    Worker* worker = findEmployeeById(id);
    if (worker == nullptr) {
        std::cout << "Employee with ID " << id << " not found.\n";
        return false;
    }

    std::cout << "\n========================================\n";
    std::cout << "          Modify Employee               \n";
    std::cout << "========================================\n";
    std::cout << "Current information:\n";
    worker->showInfo();

    // 获取新信息
    std::string newName;
    int newDeptId;

    std::cout << "Enter new name (press Enter to keep current): ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, newName);

    // 如果用户输入了姓名，则更新
    if (!newName.empty()) {
        worker->setName(newName);
    }

    std::cout << "Enter new department ID (or -1 to keep current): ";
    std::cin >> newDeptId;

    if (newDeptId != -1) {
        worker->setDeptId(newDeptId);
    }

    m_unsavedChanges = true;

    std::cout << "------------------------------------------\n";
    std::cout << "Employee modified successfully!\n";
    std::cout << "New information:\n";
    worker->showInfo();
    std::cout << "------------------------------------------\n";

    return true;
}

// ============== 查找功能 ==============

/**
 * @brief 按编号查找职工
 * @param id 要查找的职工编号
 * @return 找到的职工指针，如果未找到则返回nullptr
 */
Worker* EmployeeManager::findEmployeeById(int id) {
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        if (m_employeeArray[i]->getId() == id) {
            return m_employeeArray[i];
        }
    }
    return nullptr;
}

/**
 * @brief 按姓名查找职工
 * @param name 要查找的职工姓名
 * @return 找到的职工指针，如果未找到则返回nullptr
 */
Worker* EmployeeManager::findEmployeeByName(std::string name) {
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        if (m_employeeArray[i]->getName() == name) {
            return m_employeeArray[i];
        }
    }
    return nullptr;
}

/**
 * @brief 按部门查找职工
 * @param deptId 要查找的部门编号
 * @return 指定部门职工指针的向量
 */
std::vector<Worker*> EmployeeManager::findEmployeesByDept(int deptId) {
    std::vector<Worker*> result;
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        if (m_employeeArray[i]->getDeptId() == deptId) {
            result.push_back(m_employeeArray[i]);
        }
    }
    return result;
}

/**
 * @brief 按类型查找职工
 * @param type 要查找的职工类型
 * @return 指定类型职工指针的向量
 */
std::vector<Worker*> EmployeeManager::findEmployeesByType(WorkerType type) {
    std::vector<Worker*> result;
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        if (m_employeeArray[i]->getWorkerType() == type) {
            result.push_back(m_employeeArray[i]);
        }
    }
    return result;
}

/**
 * @brief 综合查找职工功能
 * @details 提供按编号、姓名、部门或类型查找的选项
 */
void EmployeeManager::searchEmployee() {
    if (isEmpty()) {
        std::cout << "No employees in the system.\n";
        return;
    }

    std::cout << "\n========================================\n";
    std::cout << "          Search Employee               \n";
    std::cout << "========================================\n";
    std::cout << "  1. Search by ID\n";
    std::cout << "  2. Search by Name\n";
    std::cout << "  3. Search by Department\n";
    std::cout << "  4. Search by Type\n";
    std::cout << "  0. Back to main menu\n";
    std::cout << "Enter choice: ";

    int choice;
    std::cin >> choice;

    switch (choice) {
        case 1: {
            int id;
            std::cout << "Enter employee ID: ";
            std::cin >> id;
            Worker* worker = findEmployeeById(id);
            if (worker != nullptr) {
                std::cout << "\nEmployee found:\n";
                worker->showInfo();
            } else {
                std::cout << "Employee with ID " << id << " not found.\n";
            }
            break;
        }
        case 2: {
            std::string name;
            std::cout << "Enter employee name: ";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::getline(std::cin, name);
            Worker* worker = findEmployeeByName(name);
            if (worker != nullptr) {
                std::cout << "\nEmployee found:\n";
                worker->showInfo();
            } else {
                std::cout << "Employee with name '" << name << "' not found.\n";
            }
            break;
        }
        case 3: {
            int deptId;
            std::cout << "Enter department ID: ";
            std::cin >> deptId;
            std::vector<Worker*> results = findEmployeesByDept(deptId);
            if (!results.empty()) {
                std::cout << "\nFound " << results.size() << " employee(s) in department " << deptId << ":\n";
                for (size_t i = 0; i < results.size(); i++) {
                    results[i]->showInfo();
                }
            } else {
                std::cout << "No employees found in department " << deptId << ".\n";
            }
            break;
        }
        case 4: {
            std::cout << "Select employee type:\n";
            std::cout << "  1. Ordinary Employee\n";
            std::cout << "  2. Manager\n";
            std::cout << "  3. Boss\n";
            int typeChoice;
            std::cin >> typeChoice;
            WorkerType type;
            switch (typeChoice) {
                case 1: type = ORDINARY_EMPLOYEE; break;
                case 2: type = MANAGER; break;
                case 3: type = BOSS; break;
                default: std::cout << "Invalid choice.\n"; return;
            }
            std::vector<Worker*> results = findEmployeesByType(type);
            if (!results.empty()) {
                std::cout << "\nFound " << results.size() << " employee(s) of type " << getWorkerTypeString(type) << ":\n";
                for (size_t i = 0; i < results.size(); i++) {
                    results[i]->showInfo();
                }
            } else {
                std::cout << "No employees found of type " << getWorkerTypeString(type) << ".\n";
            }
            break;
        }
        case 0:
            return;
        default:
            std::cout << "Invalid choice.\n";
    }
}

// ============== 排序功能 ==============

/**
 * @brief 对职工排序
 * @param criteria 排序标准（按编号、姓名或部门）
 * @param order 排序顺序（升序或降序）
 */
void EmployeeManager::sortEmployees(SortCriteria criteria, SortOrder order) {
    if (isEmpty()) {
        std::cout << "No employees to sort.\n";
        return;
    }

    std::cout << "Sorting employees...\n";

    // 根据标准定义比较函数
    switch (criteria) {
        case SORT_BY_ID:
            if (order == ASCENDING) {
                std::sort(m_employeeArray.begin(), m_employeeArray.end(),
                    [](Worker* a, Worker* b) { return a->getId() < b->getId(); });
            } else {
                std::sort(m_employeeArray.begin(), m_employeeArray.end(),
                    [](Worker* a, Worker* b) { return a->getId() > b->getId(); });
            }
            break;
        case SORT_BY_NAME:
            if (order == ASCENDING) {
                std::sort(m_employeeArray.begin(), m_employeeArray.end(),
                    [](Worker* a, Worker* b) { return a->getName() < b->getName(); });
            } else {
                std::sort(m_employeeArray.begin(), m_employeeArray.end(),
                    [](Worker* a, Worker* b) { return a->getName() > b->getName(); });
            }
            break;
        case SORT_BY_DEPT:
            if (order == ASCENDING) {
                std::sort(m_employeeArray.begin(), m_employeeArray.end(),
                    [](Worker* a, Worker* b) { return a->getDeptId() < b->getDeptId(); });
            } else {
                std::sort(m_employeeArray.begin(), m_employeeArray.end(),
                    [](Worker* a, Worker* b) { return a->getDeptId() > b->getDeptId(); });
            }
            break;
    }

    m_unsavedChanges = true;
    std::cout << "Sorting completed!\n";
}

/**
 * @brief 显示排序选项菜单
 */
void EmployeeManager::showSortMenu() {
    if (isEmpty()) {
        std::cout << "No employees to sort.\n";
        return;
    }

    std::cout << "\n========================================\n";
    std::cout << "           Sort Employees               \n";
    std::cout << "========================================\n";
    std::cout << "Sort by:\n";
    std::cout << "  1. Employee ID\n";
    std::cout << "  2. Name\n";
    std::cout << "  3. Department ID\n";
    std::cout << "Enter choice (1-3): ";

    int criteriaChoice;
    std::cin >> criteriaChoice;

    while (criteriaChoice < 1 || criteriaChoice > 3) {
        std::cout << "Invalid choice. Please enter 1-3: ";
        std::cin >> criteriaChoice;
    }

    std::cout << "Sort order:\n";
    std::cout << "  1. Ascending\n";
    std::cout << "  2. Descending\n";
    std::cout << "Enter choice (1-2): ";

    int orderChoice;
    std::cin >> orderChoice;

    SortCriteria criteria;
    SortOrder order;

    switch (criteriaChoice) {
        case 1: criteria = SORT_BY_ID; break;
        case 2: criteria = SORT_BY_NAME; break;
        case 3: criteria = SORT_BY_DEPT; break;
    }

    switch (orderChoice) {
        case 1: order = ASCENDING; break;
        case 2: order = DESCENDING; break;
    }

    sortEmployees(criteria, order);

    // 显示排序后的结果
    std::cout << "\nSorted employee list:\n";
    showAllEmployees();
}

// ============== 文件操作 ==============

/**
 * @brief 保存职工数据到文件
 * @param filename 要保存数据的文件名
 * @return 如果保存成功返回true，否则返回false
 */
bool EmployeeManager::saveToFile(std::string filename) {
    std::ofstream ofs(filename.c_str());

    if (!ofs.is_open()) {
        std::cout << "Error: Could not open file '" << filename << "' for writing.\n";
        return false;
    }

    // 将每个职工的数据写入文件
    // 格式: id,name,deptId,type
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        ofs << m_employeeArray[i]->getId() << ","
            << m_employeeArray[i]->getName() << ","
            << m_employeeArray[i]->getDeptId() << ","
            << getWorkerTypeString(m_employeeArray[i]->getWorkerType()) << "\n";
    }

    ofs.close();
    m_unsavedChanges = false;

    std::cout << "Data saved successfully to '" << filename << "'.\n";
    std::cout << "Total " << m_employeeArray.size() << " employee(s) saved.\n";
    return true;
}

/**
 * @brief 从文件加载职工数据
 * @param filename 要加载数据的文件名
 * @return 如果加载成功返回true，否则返回false
 */
bool EmployeeManager::loadFromFile(std::string filename) {
    std::ifstream ifs(filename.c_str());

    if (!ifs.is_open()) {
        // 文件不存在不是错误 - 只是返回false
        return false;
    }

    // 先清除现有数据
    clearAllEmployees();

    std::string line;
    while (std::getline(ifs, line)) {
        if (line.empty()) continue;

        // 解析CSV行: id,name,deptId,type
        int id, deptId;
        std::string name, typeStr;

        // 简单解析 - 生产环境中应使用专业的CSV解析器
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);

        if (pos1 == std::string::npos || pos2 == std::string::npos || pos3 == std::string::npos) {
            std::cout << "Warning: Skipping malformed line: " << line << "\n";
            continue;
        }

        id = atoi(line.substr(0, pos1).c_str());
        name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        deptId = atoi(line.substr(pos2 + 1, pos3 - pos2 - 1).c_str());
        typeStr = line.substr(pos3 + 1);

        WorkerType type = getWorkerTypeFromString(typeStr);

        // 创建适当的worker对象
        Worker* worker = nullptr;
        switch (type) {
            case ORDINARY_EMPLOYEE:
                worker = new Employee(id, name, deptId);
                break;
            case MANAGER:
                worker = new Manager(id, name, deptId);
                break;
            case BOSS:
                worker = new Boss(id, name, deptId);
                break;
            default:
                std::cout << "Warning: Unknown worker type '" << typeStr << "' - skipping.\n";
                continue;
        }

        m_employeeArray.push_back(worker);
    }

    ifs.close();

    std::cout << "Data loaded successfully from '" << filename << "'.\n";
    std::cout << "Total " << m_employeeArray.size() << " employee(s) loaded.\n";

    return true;
}

/**
 * @brief 检查是否有未保存的数据
 */
bool EmployeeManager::hasUnsavedData() const {
    return m_unsavedChanges;
}

/**
 * @brief 标记数据已保存
 */
void EmployeeManager::markDataAsSaved() {
    m_unsavedChanges = false;
}

// ============== 工具函数 ==============

/**
 * @brief 清空所有职工
 * @note 此操作不可逆
 */
void EmployeeManager::clearAllEmployees() {
    if (isEmpty()) {
        std::cout << "System is already empty.\n";
        return;
    }

    // 让用户确认
    std::cout << "\n========================================\n";
    std::cout << "      WARNING: Clear All Employees     \n";
    std::cout << "========================================\n";
    std::cout << "This action will DELETE ALL " << getEmployeeCount() << " employees.\n";
    std::cout << "This action CANNOT be undone!\n";
    std::cout << "Are you sure? Type 'yes' to confirm: ";

    std::string confirm;
    std::cin >> confirm;

    if (confirm != "yes") {
        std::cout << "Operation cancelled.\n";
        return;
    }

    // 释放每个职工的内存
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        if (m_employeeArray[i] != nullptr) {
            delete m_employeeArray[i];
            m_employeeArray[i] = nullptr;
        }
    }
    m_employeeArray.clear();
    m_unsavedChanges = true;

    std::cout << "All employees have been cleared.\n";
}

/**
 * @brief 获取职工总数
 */
int EmployeeManager::getEmployeeCount() const {
    return static_cast<int>(m_employeeArray.size());
}

/**
 * @brief 检查系统是否为空
 */
bool EmployeeManager::isEmpty() const {
    return m_employeeArray.empty();
}

/**
 * @brief 生成新的唯一职工编号
 * @return 新的唯一编号（最大现有编号 + 1）
 */
int EmployeeManager::generateNewId() {
    if (isEmpty()) {
        return 1; // 从编号1开始
    }

    int maxId = 0;
    for (size_t i = 0; i < m_employeeArray.size(); i++) {
        if (m_employeeArray[i]->getId() > maxId) {
            maxId = m_employeeArray[i]->getId();
        }
    }
    return maxId + 1;
}

/**
 * @brief 获取职工类型的字符串表示
 */
std::string EmployeeManager::getWorkerTypeString(WorkerType type) const {
    switch (type) {
        case ORDINARY_EMPLOYEE: return "Ordinary Employee";
        case MANAGER: return "Manager";
        case BOSS: return "Boss";
        default: return "Unknown";
    }
}

/**
 * @brief 将字符串转换为WorkerType
 */
WorkerType EmployeeManager::getWorkerTypeFromString(const std::string& typeStr) const {
    if (typeStr == "Ordinary Employee") return ORDINARY_EMPLOYEE;
    if (typeStr == "Manager") return MANAGER;
    if (typeStr == "Boss") return BOSS;
    return ORDINARY_EMPLOYEE; // 默认值
}
