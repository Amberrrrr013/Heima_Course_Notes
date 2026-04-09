# 职工管理系统 (Employee Management System)

一个全面的C++控制台应用程序，用于管理具有层级结构的职工。

## 概述 (Overview)

本职工管理系统实现了面向对象编程原则，包括继承、多态和抽象。它提供了一个菜单驱动的界面来管理职工，具有多种功能。

## 职工层级 (Employee Hierarchy)

系统实现了三个层级的职工：

### 1. 老板 (Boss)
- **职责**：管理公司所有事务
- **层级**：顶层
- **汇报对象**：无（最高权力）

### 2. 经理 (Manager)
- **职责**：完成老板分配的任务并向员工分配工作
- **层级**：中层
- **汇报对象**：老板

### 3. 普通员工 (Ordinary Employee)
- **职责**：完成经理分配的任务
- **层级**：底层
- **汇报对象**：经理

## 项目结构 (Project Structure)

```
employee_management_system/
├── worker.h          # Abstract base class header
├── worker.cpp        # Abstract base class implementation
├── employee.h        # Ordinary Employee class header
├── employee.cpp      # Ordinary Employee class implementation
├── manager.h         # Manager class header
├── manager.cpp       # Manager class implementation
├── boss.h            # Boss class header
├── boss.cpp          # Boss class implementation
├── employeeManager.h # Management system header
├── employeeManager.cpp # Management system implementation
├── main.cpp          # Main entry point
└── README.md         # This file
```

## Features

### Core CRUD Operations
- **Add Employee**: Create new employees of any type (Ordinary Employee, Manager, Boss)
- **Show Employees**: Display all employees with their information
- **Delete Employee**: Remove an employee by ID
- **Modify Employee**: Update an employee's name and department

### Search Functionality
- Search by Employee ID
- Search by Name
- Search by Department ID
- Search by Employee Type (Ordinary Employee, Manager, Boss)

### Sorting
- Sort by Employee ID (ascending/descending)
- Sort by Name (ascending/descending)
- Sort by Department ID (ascending/descending)

### Data Persistence
- **Save to File**: Save all employee data to a text file (CSV format)
- **Load from File**: Load employee data from a text file on startup

### System Functions
- **Clear All (rm -rf)**: Delete all employees with confirmation
- **Exit System**: Safe exit with unsaved changes warning

## Building the Project

### Using Command Line (g++)

```bash
cd d:\CPP\courses_heima\level2_learn\class_learning\employee_management_system
g++ -std=c++11 worker.cpp employee.cpp manager.cpp boss.cpp employeeManager.cpp main.cpp -o employeeManager
```

### Using Visual Studio
1. Create a new Console Application project
2. Add all .cpp and .h files to the project
3. Build and run

### Compile Command (MinGW on Windows)
```bash
g++ worker.cpp employee.cpp manager.cpp boss.cpp employeeManager.cpp main.cpp -o employeeManager.exe
```

## Running the Application

After compilation, run the executable:
```bash
./employeeManager.exe
```

## Usage Guide

### Main Menu Options

```
========================================
    Employee Management System Menu
========================================
  1. Add Employee
  2. Show All Employees
  3. Delete Employee
  4. Modify Employee
  5. Search Employee
  6. Sort Employees
  7. Clear All Employees (rm -rf)
  8. Save Data to File
  9. Load Data from File
  0. Exit System
========================================
```

### Adding an Employee
1. Select option 1
2. Choose employee type (1-Ordinary Employee, 2-Manager, 3-Boss)
3. Enter name
4. Enter department ID
5. Employee is added with auto-generated unique ID

### Searching for Employees
1. Select option 5
2. Choose search criteria:
   - 1: Search by ID (exact match)
   - 2: Search by Name (exact match)
   - 3: Search by Department (all employees in department)
   - 4: Search by Type (all employees of selected type)

### Sorting Employees
1. Select option 6
2. Choose sort criteria (1-ID, 2-Name, 3-Department)
3. Choose sort order (1-Ascending, 2-Descending)

### Data File Format
The system saves data in CSV format:
```
id,name,deptId,type
```

Example:
```
1,John Doe,101,Ordinary Employee
2,Jane Smith,101,Manager
3,CEO Name,1,Boss
```

## Class Design

### Worker (Abstract Base Class)
- Pure virtual function `showInfo()` - displays employee information
- Pure virtual function `getJobTitle()` - returns job title string
- Common properties: ID, Name, Department ID, Worker Type
- Virtual destructor for proper cleanup

### Employee, Manager, Boss (Derived Classes)
- Implement `showInfo()` and `getJobTitle()` virtual functions
- Each has unique `getResponsibilities()` method
- Worker type set appropriately in constructors

### EmployeeManager (Management Class)
- Manages a dynamic array of Worker pointers
- Implements all CRUD, search, sort, and file operations
- Handles memory management (allocation/deallocation)
- Tracks unsaved changes flag

## Important Notes

### Memory Management
- The system uses dynamic memory allocation for employee objects
- All allocated memory is properly freed in the destructor
- Never delete objects directly - use the system's delete function

### Data Persistence
- Data is automatically loaded from `employeeData.txt` on startup
- Use "Save Data" option to persist changes
- The system warns you about unsaved changes on exit

### Sorting Stability
- The sorting algorithm is stable (std::sort with lambda comparators)
- Original relative order is preserved for equal elements

### ID Generation
- IDs are auto-generated sequentially (1, 2, 3, ...)
- Deleted IDs are not reused
- Maximum ID is tracked for new ID generation

## File Format Details

### Save File Location
Default filename: `employeeData.txt` (in the same directory as the executable)

### CSV Format
Each line represents one employee:
```
employeeId,employeeName,departmentId,employeeType
```

### Employee Types in File
- "Ordinary Employee"
- "Manager"
- "Boss"

## Error Handling

- Invalid menu choices are rejected with error message
- File operations check for file existence before reading
- Empty system operations are handled gracefully
- Input validation for all user inputs

## Future Improvements

Possible enhancements for future versions:
- [ ] Add password authentication
- [ ] Export to Excel/CSV with formatting
- [ ] Add employee照片 (photo) support
- [ ] Department management (CRUD for departments)
- [ ] Salary management for each employee type
- [ ] Search by partial name (fuzzy search)
- [ ] Backup/restore functionality
- [ ] Undo/redo operations

## License

This project is for educational purposes.

## Author

C++ Learner
Date: 2026-03-31
