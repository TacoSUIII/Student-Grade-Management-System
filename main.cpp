#include <iostream>
#include <string>

using namespace std;

class Student {
private:
    string id;
    string name;
    string className;
    double chinese;
    double math;
    double english;
    double total;
    double average;

public:

   Student() {
        id="";
        name="";
        className="";
        chinese=0;
        math=0;
        english=0;
        total=0;
        average=0;
    }

    Student(string new_id, string new_name, string new_class,
            double c, double m, double e) {
        id=new_id;
        name=new_name;
        className=new_class;
        chinese=c;
        math=m;
        english=e;
        calculateScores();
    }
    void calculateScores() {
        total=chinese+math+english;
        average=total/3.0;
    }

    string getId()const{return id;}
    string getName()const{return name;}
    string getClassName()const{return className;}
    double getChinese()const{return chinese;}
    double getMath()const{return math;}
    double getEnglish()const{return english;}
    double getTotal()const{return total;}
    double getAverage()const{return average;}

    void setId(string new_id){id=new_id;}
    void setName(string new_name){name=new_name;}
    void setClassName(string new_class){className=new_class;}
    void setChinese(double score){chinese=score;calculateScores();}
    void setMath(double score) {math=score;calculateScores();}
    void setEnglish(double score){english=score;calculateScores();}

    // 重载
    bool operator==(const Student& other) const {
        return id == other.id;
    }

    // 显示学生信息
    void display() const {
        cout << "======================================" << endl;
        cout << "学号: " << id << endl;
        cout << "姓名: " << name << endl;
        cout << "班级: " << className << endl;
        cout << "语文成绩: " << chinese << endl;
        cout << "数学成绩: " << math << endl;
        cout << "英语成绩: " << english << endl;
        cout << "总分: " << total << endl;
        cout << "平均分: " << average << endl;
        cout << "======================================" << endl;
    }

    void displaySimple() const {
        cout << id << "\t" << name << "\t" << className
             << "\t" << chinese << "\t" << math
             << "\t" << english << "\t" << total
             << "\t" << average << endl;
    }
};

class Node {
private:
    Student data;
    Node* next;

public:
    Node() : next(nullptr) {}

    Node(Student& new_data, Node* new_next = nullptr) {
        data = new_data;
        next = new_next;
    }

    void insertAfter(Node* new_node) {
        new_node->next = this->next;
        this->next = new_node;
    }

    void deleteAfter() {
        if (this->next == nullptr) return;

        Node* temp = this->next;
        this->next = this->next->next;
        delete temp;
    }

    Student& getData() { return data; }

    Node* getNext() { return next; }

    void setNext(Node* node) { next = node; }
};

class LinkedList {
private:
    Node* head;
    int size;

public:
    LinkedList() {
        head = new Node();
        size = 0;
    }

    ~LinkedList() {
        clear();
        delete head;
    }

    void clear() {
        Node* current = head->getNext();
        while (current != nullptr) {
            Node* temp = current;
            current = current->getNext();
            delete temp;
        }
        head->setNext(nullptr);
        size = 0;
    }

    void insertAtEnd(Student& new_data) {
        Node* new_node = new Node(new_data);
        Node* current = head;

        while (current->getNext() != nullptr) {
            current = current->getNext();
        }

        current->insertAfter(new_node);
        size++;
    }

    // 查找
    Student* findById(string id) {
        Node* current = head->getNext();

        while (current != nullptr) {
            if (current->getData().getId() == id) {
                return &(current->getData());
            }
            current = current->getNext();
        }

        return nullptr;
    }

    // 删除
    bool deleteById(string id) {
        Node* prev = head;
        Node* current = head->getNext();

        while (current != nullptr) {
            if (current->getData().getId() == id) {
                prev->deleteAfter();
                size--;
                return true;
            }
            prev = current;
            current = current->getNext();
        }

        return false;
    }

    int getSize() const { return size; }

    // 显示所有学生信息
    void displayAll() const {
        if (size == 0) {
            cout << "当前没有学生记录！" << endl;
            return;
        }

        cout << "\n==============================================================" << endl;
        cout << "学号     \t姓名\t班级     \t语文\t数学\t英语\t总分  \t平均分" << endl;
        cout << "==============================================================" << endl;

        Node* current = head->getNext();
        while (current != nullptr) {
            current->getData().displaySimple();
            current = current->getNext();
        }
        cout << "==============================================================" << endl;
        cout << "总共 " << size << " 条记录" << endl;
    }

    //按总分排序
   void sortByTotal(bool descending = true) {
    if (size < 2) return;

    for (int i = 0; i < size - 1; i++) {
        Node* current = head->getNext();
        Node* nextNode = current->getNext();

        for (int j = 0; j < size - i - 1; j++) {
            bool shouldSwap = descending ?
                (current->getData().getTotal() < nextNode->getData().getTotal()) :
                (current->getData().getTotal() > nextNode->getData().getTotal());

            if (shouldSwap) {
                Student temp = current->getData();
                current->getData() = nextNode->getData();
                nextNode->getData() = temp;
            }

            current = nextNode;
            nextNode = nextNode->getNext();
        }
    }
}

    Student* getAllStudentsArray() const {
        if (size == 0) return nullptr;

        Student* students = new Student[size];
        Node* current = head->getNext();

        for (int i = 0; i < size && current != nullptr; i++) {
            students[i] = current->getData();
            current = current->getNext();
        }

        return students;
    }

    // 计算平均分
    void calculateClassStats() const {
        if (size == 0) {
            cout << "没有学生记录，无法计算统计信息！" << endl;
            return;
        }

        double totalChinese = 0, totalMath = 0, totalEnglish = 0;
        double totalAll = 0;

        Node* current = head->getNext();
        while (current != nullptr) {
            totalChinese += current->getData().getChinese();
            totalMath += current->getData().getMath();
            totalEnglish += current->getData().getEnglish();
            totalAll += current->getData().getTotal();
            current = current->getNext();
        }

        cout << "\n============== 班级成绩统计 ==============" << endl;
        cout << "总人数: " << size << endl;
        cout << "语文平均分: " << totalChinese / size << endl;
        cout << "数学平均分: " << totalMath / size << endl;
        cout << "英语平均分: " << totalEnglish / size << endl;
        cout << "总平均分: " << totalAll / (3.0 * size) << endl;
        cout << "==========================================" << endl;
    }

    // 生成简单报表
    void generateReport() {
        if (size == 0) {
            cout << "没有学生记录，无法生成报表！" << endl;
            return;
        }

        cout << "\n==================== 学生成绩报表 ====================" << endl;

        // 降序排序
        sortByTotal(true);

        cout << "排名\t学号     \t姓名\t班级     \t总分   \t平均分" << endl;
        cout << "----------------------------------------------------" << endl;

        Node* current = head->getNext();
        int rank = 1;
        while (current != nullptr) {
            cout << rank << "\t"
                 << current->getData().getId() << "\t"
                 << current->getData().getName() << "\t"
                 << current->getData().getClassName() << "\t"
                 << current->getData().getTotal() << "\t"
                 << current->getData().getAverage() << endl;
            current = current->getNext();
            rank++;
        }

        cout << "====================================================" << endl;

        // 显示统计信息
        calculateClassStats();
    }
};

//系统
void displayMenu() {
    cout << "\n=============== 学生成绩管理系统 ===============" << endl;
    cout << "1. 添加学生信息" << endl;
    cout << "2. 查找学生信息" << endl;
    cout << "3. 修改学生信息" << endl;
    cout << "4. 删除学生信息" << endl;
    cout << "5. 显示所有学生" << endl;
    cout << "6. 按总分排序" << endl;
    cout << "7. 统计班级成绩" << endl;
    cout << "8. 生成成绩报表" << endl;
    cout << "0. 退出系统" << endl;
    cout << "==============================================" << endl;
    cout << "请选择操作 (0-9): ";
}

//增加
void addStudent(LinkedList& list) {
    string id, name, className;
    double chinese, math, english;

    cout << "\n--- 添加学生信息 ---" << endl;

    // 检查学号是否已存在
    while (true) {
        cout << "请输入学号: ";
        cin >> id;

        if (list.findById(id) != nullptr) {
            cout << "该学号已存在，请重新输入！" << endl;
        } else {
            break;
        }
    }

    cout << "请输入姓名: ";
    cin >> name;

    cout << "请输入班级: ";
    cin >> className;

    cout << "请输入语文成绩: ";
    cin >> chinese;

    cout << "请输入数学成绩: ";
    cin >> math;

    cout << "请输入英语成绩: ";
    cin >> english;

    if (chinese < 0 || chinese > 100 || math < 0 || math > 100 || english < 0 || english > 100) {
        cout << "错误：成绩必须在0-100之间！" << endl;
        return;
    }

    Student newStudent(id, name, className, chinese, math, english);
    list.insertAtEnd(newStudent);

    cout << "学生信息添加成功！" << endl;
}

//查找
void searchStudent(LinkedList& list) {
    string id;

    cout << "\n--- 查找学生信息 ---" << endl;
    cout << "请输入要查找的学生学号: ";
    cin >> id;

    Student* found = list.findById(id);
    if (found != nullptr) {
        cout << "\n查找成功！学生信息如下：" << endl;
        found->display();
    } else {
        cout << "未找到学号为 " << id << " 的学生！" << endl;
    }
}

//修改
void modifyStudent(LinkedList& list) {
    string id;

    cout << "\n--- 修改学生信息 ---" << endl;
    cout << "请输入要修改的学生学号: ";
    cin >> id;

    Student* found = list.findById(id);
    if (found == nullptr) {
        cout << "未找到学号为 " << id << " 的学生！" << endl;
        return;
    }

    cout << "\n当前学生信息：" << endl;
    found->display();

    cout << "\n请输入新的信息（直接回车则保留原值）：" << endl;

    string input;
    double score;

    // 修改姓名
    cout << "姓名 [" << found->getName() << "]: ";
    cin.ignore();
    getline(cin, input);
    if (!input.empty()) {
        found->setName(input);
    }

    // 修改班级
    cout << "班级 [" << found->getClassName() << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        found->setClassName(input);
    }

    // 修改语文成绩
    cout << "语文成绩 [" << found->getChinese() << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        try {
            score = stod(input);
            if (score >= 0 && score <= 100) {
                found->setChinese(score);
            } else {
                cout << "成绩必须在0-100之间，保留原值。" << endl;
            }
        } catch (...) {
            cout << "输入无效，保留原值。" << endl;
        }
    }

    // 修改数学成绩
    cout << "数学成绩 [" << found->getMath() << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        try {
            score = stod(input);
            if (score >= 0 && score <= 100) {
                found->setMath(score);
            } else {
                cout << "成绩必须在0-100之间，保留原值。" << endl;
            }
        } catch (...) {
            cout << "输入无效，保留原值。" << endl;
        }
    }

    // 修改英语成绩
    cout << "英语成绩 [" << found->getEnglish() << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        try {
            score = stod(input);
            if (score >= 0 && score <= 100) {
                found->setEnglish(score);
            } else {
                cout << "成绩必须在0-100之间，保留原值。" << endl;
            }
        } catch (...) {
            cout << "输入无效，保留原值。" << endl;
        }
    }

    cout << "学生信息修改成功！" << endl;
}

//删除
void deleteStudent(LinkedList& list) {
    string id;

    cout << "\n--- 删除学生信息 ---" << endl;
    cout << "请输入要删除的学生学号: ";
    cin >> id;

    char confirm;
    cout << "确定要删除学号为 " << id << " 的学生吗？(y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        if (list.deleteById(id)) {
            cout << "学生信息删除成功！" << endl;
        } else {
            cout << "未找到学号为 " << id << " 的学生！" << endl;
        }
    } else {
        cout << "取消删除操作。" << endl;
    }
}

void displaySortedByTotal(LinkedList& list) {
    cout << "\n--- 按总分排序 ---" << endl;
    cout << "请选择排序方式：" << endl;
    cout << "1. 从高到低（降序）" << endl;
    cout << "2. 从低到高（升序）" << endl;
    cout << "请选择 (1-2): ";

    int choice;
    cin >> choice;

    if (choice == 1) {
        list.sortByTotal(true);
        cout << "\n按总分从高到低排序：" << endl;
    } else if (choice == 2) {
        list.sortByTotal(false);
        cout << "\n按总分从低到高排序：" << endl;
    } else {
        cout << "无效选择！" << endl;
        return;
    }

    list.displayAll();
}

int main() {
    LinkedList studentList;
    int choice;

    //示例
    Student s1("25251001", "一", "人工智能1班", 85.5, 92.0, 78.5);
    Student s2("25251002", "二", "人工智能2班", 76.0, 88.5, 90.0);
    Student s3("25251003", "三", "人工智能2班", 92.5, 85.0, 79.0);

    studentList.insertAtEnd(s1);
    studentList.insertAtEnd(s2);
    studentList.insertAtEnd(s3);

    cout << "欢迎使用学生成绩管理系统" << endl;
    cout << "系统包含3条示例数据。" << endl;

    while (true) {
        displayMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent(studentList);
                break;
            case 2:
                searchStudent(studentList);
                break;
            case 3:
                modifyStudent(studentList);
                break;
            case 4:
                deleteStudent(studentList);
                break;
            case 5:
                studentList.displayAll();
                break;
            case 6:
                displaySortedByTotal(studentList);
                break;
            case 7:
                studentList.calculateClassStats();
                break;
            case 8:
                studentList.generateReport();
                break;
            case 0:
                cout << "\n感谢使用学生成绩管理系统，再见！" << endl;
                return 0;
            default:
                cout << "无效选择，请重新输入！" << endl;
                break;
        }
    }

    return 0;
}
