#pragma once
#include <vector>
#include <cstdlib>
#include <cstdio>
#include <Equipment.hpp>

struct Node
{
    Equipment* equip;
    Node* left = nullptr;
    Node* right = nullptr;
    Node(Equipment* e) : equip(e){}
};

class BST
{
private:
    Node* insert(Node* n, Equipment* e)
    {
        // 修复：原来写成 if(n = nullptr)，是赋值，首次插入会空指针崩溃
        if (n == nullptr) return new Node(e);
        if (e->name_ < n->equip->name_) n->left = insert(n->left, e);
        else if (e->name_ > n->equip->name_) n->right = insert(n->right, e);
        return n;   
    }

    Node* findmin(Node* n)
    {
        while (n && n->left) n = n->left;
        return n;
    }

    Node* pop(Node* n, const std::string& name)
    {
        if (n == nullptr) return nullptr;
        if (name < n->equip->name_) n->left = pop(n->left, name);
        else if (name > n->equip->name_) n->right = pop(n->right, name);
        else {
            if (n->left == nullptr) { Node* r = n->right; delete n; return r; }
            if (n->right == nullptr) { Node* l = n->left;  delete n; return l; }
            Node* minnode = findmin(n->right);
            n->equip = minnode->equip;   // 修复：原来错误地给参数 e 赋值
            n->right = pop(n->right, minnode->equip->name_);
        }
        return n;
    }

    Equipment* search(Node* n, const std::string& name)
    {
        if (n == nullptr) return nullptr;
        if (name == n->equip->name_) return n->equip;   // 修复：原来返回 root_->equip
        else if (name < n->equip->name_) return search(n->left, name);
        else return search(n->right, name);
    }

    static void collect(Node* n, std::vector<Equipment*>& out)
    {
        if (n == nullptr) return;
        out.push_back(n->equip);
        collect(n->left, out);
        collect(n->right, out);
    }

public:
    Node* root_ = nullptr;

    void for_insert(Equipment* e) { root_ = insert(root_, e); }
    void for_pop(Equipment* e)    { if (e) root_ = pop(root_, e->name_); }
    Equipment* for_search(const std::string& name) { return search(root_, name); }

    static std::vector<Equipment*> to_vector(Node* n)
    {
        std::vector<Equipment*> result;   // 修复：原来是 static 局部变量，多次调用结果会累加
        collect(n, result);
        return result;
    }
};

// 判断两个日期（格式 dd/mm/yyyy）相差是否超过 7 天
bool exceeds7Days(const std::string& date1, const std::string& date2) {
    int d1, m1, y1, d2, m2, y2;
    if (std::sscanf(date1.c_str(), "%d/%d/%d", &d1, &m1, &y1) != 3) return false;
    if (std::sscanf(date2.c_str(), "%d/%d/%d", &d2, &m2, &y2) != 3) return false;

    // 日期 -> 自 1970-01-01 起的天数
    auto toDays = [](int y, unsigned m, unsigned d) -> long long {
        y -= m <= 2;
        const int era = (y >= 0 ? y : y - 399) / 400;
        const unsigned yoe = static_cast<unsigned>(y - era * 400);
        const unsigned doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
        const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return static_cast<long long>(era) * 146097 + static_cast<long long>(doe) - 719468;
    };

    long long days1 = toDays(y1, m1, d1);
    long long days2 = toDays(y2, m2, d2);

    return std::llabs(days1 - days2) > 7;
}
