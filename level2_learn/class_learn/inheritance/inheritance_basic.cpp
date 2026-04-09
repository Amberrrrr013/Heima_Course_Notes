#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：继承入门 - 代替重复劳动
 * ==========================================
 *
 * 问题背景：
 * 假设要创建编程网站的不同页面：
 * - Java页面
 * - Python页面
 * - C++页面
 *
 * 传统方式：每个页面都复制粘贴相同的代码
 * 继承方式：创建一个BasePage，其他页面继承它
 */

class BasePage {
public:
    // ==================== 1. 所有页面共有的功能 ====================

    // 导航栏
    void showNavigation() {
        cout << "========================" << endl;
        cout << "  编程网站" << endl;
        cout << "------------------------" << endl;
        cout << "| 首页 | 课程 | 讨论 |" << endl;
        cout << "========================" << endl;
    }

    // 页头
    void showHeader() {
        cout << "[页头] 网站Logo | 搜索框 | 用户登录" << endl;
    }

    // 页脚
    void showFooter() {
        cout << "[页脚] 版权所有 2026 | 联系方式 | ICP备案" << endl;
    }

    // 内容区域（基类默认实现）
    void showContent() {
        cout << "[内容] 这是默认内容" << endl;
    }

    // 统一的页面展示（模板）
    void showPage() {
        showHeader();
        showNavigation();
        showContent();
        showFooter();
    }
};


//继承的语法：
//class 子类（派生类） ： 继承方式 父类（基类）

// ==================== 2. Java课程页面 ====================
class JavaPage : public BasePage {//以public方式继承BasePage
public:
    // Java特定的内容
    void showContent() {
        cout << "\n========== Java课程页面 ==========" << endl;
        cout << "[内容] Java基础语法 | 面向对象 | Spring框架" << endl;
        cout << "难度: ★★★☆☆" << endl;
        cout << "推荐学习周期: 3个月" << endl;
    }
};


// ==================== 3. Python课程页面 ====================
class PythonPage : public BasePage {//以public方式继承BasePage
public:
    void showContent() {
        cout << "\n========== Python课程页面 ==========" << endl;
        cout << "[内容] Python基础 | 数据分析 | 机器学习" << endl;
        cout << "难度: ★★☆☆☆" << endl;
        cout << "推荐学习周期: 2个月" << endl;
    }
};


// ==================== 4. C++课程页面 ====================
class CPPPage : public BasePage {//以public方式继承BasePage
public:
    void showContent() {
        cout << "\n========== C++课程页面 ==========" << endl;
        cout << "[内容] C++基础 | STL | 设计模式" << endl;
        cout << "难度: ★★★★★" << endl;
        cout << "推荐学习周期: 6个月" << endl;
    }
};


int main() {
    cout << "========== 继承入门：编程网站页面 ==========" << endl;

    // ==================== 1. 基类页面 ====================
    cout << "\n----- 1. 基类页面（无继承）-----" << endl;
    BasePage basePage;
    basePage.showPage();

    // ==================== 2. Java页面 ====================
    cout << "\n----- 2. Java课程页面 -----" << endl;
    JavaPage javaPage;
    javaPage.showPage();  // 复用BasePage的导航、页头、页脚

    // ==================== 3. Python页面 ====================
    cout << "\n----- 3. Python课程页面 -----" << endl;
    PythonPage pythonPage;
    pythonPage.showPage();

    // ==================== 4. C++页面 ====================
    cout << "\n----- 4. C++课程页面 -----" << endl;
    CPPPage cppPage;
    cppPage.showPage();


    // ==================== 总结 ====================
    cout << "\n========== 继承的优势 ==========" << endl;
    cout << "1. 复用代码：导航、页头、页脚只需写一次" << endl;
    cout << "2. 易于维护：修改BasePage，所有页面都生效" << endl;
    cout << "3. 专注差异：每个子类只需关注自己的独特内容" << endl;
    cout << "4. 扩展方便：新增页面只需继承BasePage" << endl;

    cout << "\n对比：不用继承需要复制粘贴3份代码！" << endl;

    return 0;
}
