#include<iostream>
#include<fstream>
#include<string>
using namespace std;

/*
 * C++ 二进制文件读写
 * ======================
 *
 * 本文件涵盖：
 * 1. 二进制文件与文本文件的区别
 * 2. ofstream 写入二进制文件
 * 3. ifstream 读取二进制文件
 * 4. fstream 读写二进制文件
 * 5. 二进制文件的优点与应用场景
 */

// 定义一个学生结构体，用于二进制文件存储
struct Student {
    char name[32];   // 姓名
    int age;         // 年龄
    float score;     // 成绩
};

// ========== 1. 二进制文件与文本文件的区别 ==========

/*
 * 文本文件：
 * - 以 ASCII 码存储，每个字符占 1 字节
 * - 可直接用文本编辑器查看
 * - 存储数值时需要转换为字符形式
 *
 * 二进制文件：
 * - 数据以内存中的原始形式存储
 * - 不能直接用文本编辑器查看
 * - 存储数值时直接使用二进制形式，效率更高
 * - 数据紧凑，不浪费空间
 */

// ========== 2. ofstream 写入二进制文件 ==========

/*
 * 写入二进制文件需要：
 * 1. 以 ios::binary 模式打开文件
 * 2. 使用 write() 方法写入数据
 * 3. write() 的参数是 char* 类型，需要进行类型转换
 */
void test_ofstream_write_binary() {
    cout << "========== 2. ofstream 写入二进制文件 ==========" << endl;

    ofstream ofs;
    ofs.open("student.dat", ios::out | ios::binary);  // 二进制写模式

    if (!ofs.is_open()) {
        cout << "文件打开失败！" << endl;
        return;
    }

    // 创建学生数据
    Student s1 = {"Zhang San", 20, 95.5f};
    Student s2 = {"Li Si", 22, 88.0f};

    // 写入二进制数据
    ofs.write((const char*)&s1, sizeof(Student));
    ofs.write((const char*)&s2, sizeof(Student));

    ofs.close();
    cout << "二进制写入完成！" << endl;
}

// ========== 3. ifstream 读取二进制文件 ==========

/*
 * 读取二进制文件需要：
 * 1. 以 ios::binary 模式打开文件
 * 2. 使用 read() 方法读取数据
 * 3. 读取的字节数必须与写入时一致
 */
void test_ifstream_read_binary() {
    cout << "========== 3. ifstream 读取二进制文件 ==========" << endl;

    ifstream ifs;
    ifs.open("student.dat", ios::in | ios::binary);  // 二进制读模式

    if (!ifs.is_open()) {
        cout << "文件打开失败！" << endl;
        return;
    }

    // 读取学生数据
    Student s;
    cout << "--- 学生信息 ---" << endl;
    while (ifs.read((char*)&s, sizeof(Student))) {
        cout << "姓名：" << s.name << endl;
        cout << "年龄：" << s.age << endl;
        cout << "成绩：" << s.score << endl;
        cout << "---------------" << endl;
    }

    ifs.close();
}

// ========== 4. fstream 读写二进制文件 ==========

/*
 * fstream 同样支持二进制模式下的读写操作
 * 可以使用 seekg/seekp 定位读写位置
 */
void test_fstream_binary_rw() {
    cout << "========== 4. fstream 读写二进制文件 ==========" << endl;

    fstream fs;
    fs.open("data.bin", ios::in | ios::out | ios::binary | ios::trunc);

    if (!fs.is_open()) {
        cout << "文件打开失败！" << endl;
        return;
    }

    // 写入整数数组
    int nums[] = {10, 20, 30, 40, 50};
    fs.write((const char*)nums, sizeof(nums));

    // 定位到文件开头读取
    fs.seekg(0, ios::beg);
    cout << "--- 读取整数数组 ---" << endl;
    int read_nums[5];
    fs.read((char*)read_nums, sizeof(read_nums));

    for (int i = 0; i < 5; i++) {
        cout << read_nums[i] << " ";
    }
    cout << endl;

    // 读取第3个整数（索引2）
    fs.seekg(2 * sizeof(int), ios::beg);
    int third_num;
    fs.read((char*)&third_num, sizeof(int));
    cout << "第3个数是：" << third_num << endl;

    fs.close();
}

// ========== 5. 二进制文件的优点与应用场景 ==========

/*
 * 优点：
 * 1. 效率高：不需要进行数据类型到字符串的转换
 * 2. 节省空间：浮点数等数据直接存储，无格式开销
 * 3. 数据紧凑：没有空格、换行等分隔符
 *
 * 应用场景：
 * 1. 数据库文件存储
 * 2. 网络协议数据包
 * 3. 序列化对象存储
 * 4. 大型数据文件（如图像、音频、视频）
 * 5. 配置文件（有时使用）
 */

// ========== 主函数 ==========
int main() {
    test_ofstream_write_binary();  // 测试二进制写入
    test_ifstream_read_binary();    // 测试二进制读取
    test_fstream_binary_rw();      // 测试二进制读写

    return 0;
}
