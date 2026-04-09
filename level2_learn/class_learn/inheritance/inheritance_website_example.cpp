#include <iostream>
#include <string>
#include <vector>
using namespace std;

/*
 * ==========================================
 * 实战：编程网站页面继承体系
 * ==========================================
 *
 * 场景：创建一个编程教育网站，包含：
 * - 课程列表页
 * - 课程详情页
 * - 用户中心页
 * - 视频播放页
 *
 * 共性：导航栏、页头、页脚、用户登录状态
 * 差异：主体内容不同
 */

// ==================== 1. 基类：页面框架 ====================
class BasePage {
protected:
    string username;  // 当前登录用户

public:
    BasePage(string user = "游客") : username(user) {}

    // 所有页面的通用部分
    void showHeader() {
        cout << "\n╔════════════════════════════════════════╗" << endl;
        cout << "║  编程网站                    [" << username << "] ║" << endl;
        cout << "╚════════════════════════════════════════╝" << endl;
    }

    void showNavigation() {
        cout << "[首页] [课程] [讨论区] [关于我们]" << endl;
    }

    void showFooter() {
        cout << "──────────────────────────────" << endl;
        cout << "版权所有 2026 | 联系邮箱: info@coding.com" << endl;
    }

    // 纯虚函数：每个页面必须实现自己的内容
    virtual void showContent() = 0;

    // 统一页面展示
    void showPage() {
        showHeader();
        showNavigation();
        showContent();
        showFooter();
    }
};


// ==================== 2. 课程列表页 ====================
class CourseListPage : public BasePage {
private:
    vector<string> courses;

public:
    CourseListPage(string user) : BasePage(user) {
        courses = {"Java入门", "Python数据分析", "C++高性能编程"};
    }

    void showContent() override {
        cout << "\n--- 全部课程 ---" << endl;
        for (int i = 0; i < courses.size(); i++) {
            cout << (i + 1) << ". " << courses[i] << endl;
        }
        cout << "共 " << courses.size() << " 门课程" << endl;
    }
};


// ==================== 3. 课程详情页 ====================
class CourseDetailPage : public BasePage {
private:
    string courseName;
    string teacher;
    int students;

public:
    CourseDetailPage(string user, string name, string t, int s)
        : BasePage(user), courseName(name), teacher(t), students(s) {}

    void showContent() override {
        cout << "\n--- 课程详情 ---" << endl;
        cout << "课程: " << courseName << endl;
        cout << "讲师: " << teacher << endl;
        cout << "学员: " << students << " 人" << endl;
        cout << "状态: [正在学习]" << endl;
    }
};


// ==================== 4. 用户中心页 ====================
class UserCenterPage : public BasePage {
private:
    int learnHours;
    int completedCourses;

public:
    UserCenterPage(string user, int hours, int completed)
        : BasePage(user), learnHours(hours), completedCourses(completed) {}

    void showContent() override {
        cout << "\n--- 用户中心 ---" << endl;
        cout << "用户名: " << username << endl;
        cout << "学习时长: " << learnHours << " 小时" << endl;
        cout << "已完成课程: " << completedCourses << " 门" << endl;
        cout << "会员等级: VIP" << endl;
    }
};


// ==================== 5. 视频播放页 ====================
class VideoPlayerPage : public BasePage {
private:
    string videoTitle;
    int duration;  // 时长（分钟）

public:
    VideoPlayerPage(string user, string title, int d)
        : BasePage(user), videoTitle(title), duration(d) {}

    void showContent() override {
        cout << "\n--- 视频播放 ---" << endl;
        cout << "标题: " << videoTitle << endl;
        cout << "时长: " << duration << " 分钟" << endl;
        cout << "[ ▶ 播放 ] [暂停] [快进]" << endl;
        cout << "弹幕: ON | 画质: 1080P" << endl;
    }
};


int main() {
    cout << "========== 编程网站页面继承体系 ==========" << endl;

    // 假设用户已登录
    string currentUser = "张三";

    // ==================== 1. 课程列表页 ====================
    cout << "\n===== 课程列表页 =====" << endl;
    CourseListPage courseList(currentUser);
    courseList.showPage();

    // ==================== 2. 课程详情页 ====================
    cout << "\n===== 课程详情页 =====" << endl;
    CourseDetailPage javaDetail(currentUser, "Java入门到精通", "李老师", 1520);
    javaDetail.showPage();

    // ==================== 3. 用户中心页 ====================
    cout << "\n===== 用户中心页 =====" << endl;
    UserCenterPage userCenter(currentUser, 128, 5);
    userCenter.showPage();

    // ==================== 4. 视频播放页 ====================
    cout << "\n===== 视频播放页 =====" << endl;
    VideoPlayerPage video(currentUser, "1.1 变量与数据类型", 45);
    video.showPage();


    // ==================== 总结 ====================
    cout << "\n========== 继承的优势 ==========" << endl;
    cout << "1. 代码复用：导航、页头、页脚写一次就够了" << endl;
    cout << "2. 易于维护：修改BasePage，所有页面都更新" << endl;
    cout << "3. 专注业务：每个子类只关心自己的内容展示" << endl;
    cout << "4. 扩展性强：新增页面只需继承BasePage，快速创建" << endl;

    cout << "\n对比：不用继承需要为每个页面重复写导航、页头、页脚！" << endl;

    return 0;
}
