#include<iostream>
#include<fstream>
#include<string>
using namespace std;

/*
 * C++ 文本文件读写
 * ======================
 *
 * 本文件涵盖：
 * 1. ofstream 写入文本文件
 * 2. ifstream 读取文本文件
 * 3. fstream 读写文本文件
 * 4. 文本文件操作注意事项
 */

// ========== 1. ofstream 写入文本文件 ==========

/*
 * ofstream：输出文件流，用于写入文件
 * 默认以写模式打开文件，文件不存在则创建，文件存在则清空原内容
 */
void test_ofstream_write() {
    cout << "========== 1. ofstream 写入文本文件 ==========" << endl;

    ofstream ofs;
    ofs.open("test.txt", ios::out);  // 以写模式打开文件

    ofs << "姓名：张三" << endl;
    ofs << "年龄：25" << endl;
    ofs << "职业：工程师" << endl;

    ofs.close();  // 关闭文件
    cout << "写入完成！" << endl;
}

// ========== 2. ifstream 读取文本文件 ==========

/*
 * ifstream：输入文件流，用于读取文件
 * 默认以读模式打开文件，文件不存在则打开失败
 */
void test_ifstream_read() {
    cout << "========== 2. ifstream 读取文本文件 ==========" << endl;

    ifstream ifs;
    ifs.open("test.txt", ios::in);  // 以读模式打开文件

    if (!ifs.is_open()) {  // 检查文件是否成功打开
        cout << "文件打开失败！" << endl;
        return;
    }

    // 方法一：按行读取
    string line;
    cout << "--- 方法一：按行读取 ---" << endl;
    while (getline(ifs, line)) {
        cout << line << endl;
    }

    // 方法二：使用 >> 操作符（以空格为分隔符）
    // ifs.close();
    // ifs.open("test.txt", ios::in);
    // string name, age, job;
    // ifs >> name >> age >> job;
    // cout << name << " " << age << " " << job << endl;

    // 方法三：逐字符读取
    // char ch;
    // while ((ch = ifs.get()) != EOF) {
    //     cout << ch;
    // }

    ifs.close();
}

// ========== 3. fstream 读写文本文件 ==========

/*
 * fstream：同时支持读写操作
 * 可以通过指定模式进行读写切换
 */
void test_fstream_rw() {
    cout << "========== 3. fstream 读写文本文件 ==========" << endl;

    fstream fs;
    fs.open("test2.txt", ios::out | ios::in);  // 以读写模式打开

    if (!fs.is_open()) {
        cout << "文件打开失败！" << endl;
        return;
    }

    // 写入数据
    fs << "Hello World!" << endl;
    fs << "C++ File I/O" << endl;

    // 读取之前写入的内容
    cout << "--- 读取文件内容 ---" << endl;
    string content;
    while (getline(fs, content)) {
        cout << content << endl;
    }

    fs.close();
}

// ========== 4. 文本文件操作注意事项 ==========

/*
 * 注意事项：
 * 1. 打开文件后要记得关闭
 * 2. 读取文件前要检查文件是否成功打开
 * 3. 文本文件以 ASCII 码存储，读取时需要考虑编码问题
 * 4. 写模式(ios::out)会清空原文件内容，要追加请使用 ios::app
 */
void test_file_append() {
    cout << "========== 4. 文件追加模式 ==========" << endl;

    ofstream ofs;
    ofs.open("test.txt", ios::app);  // 以追加模式打开

    ofs << "追加的内容：" << "2024年" << endl;

    ofs.close();
    cout << "追加完成！" << endl;
}

// ========== 主函数 ==========
int main() {
    test_ofstream_write();     // 测试写入
    test_ifstream_read();     // 测试读取
    test_fstream_rw();        // 测试读写
    test_file_append();       // 测试追加

    return 0;
}
