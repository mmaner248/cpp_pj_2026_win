// ============================================================
// test.cpp —— 实验室设备借用管理系统测试（测试数据生成 + 验证）
// 测试内容：
//   0. 生成 1000 台随机设备（含完整信息）
//   1. 保存到文件
//   2. 模拟重启：新建管理器并从文件加载
//   3. 调用 for_remind 统计逾期人数
//   4. 按状态 / 按名称查询设备
// 说明：本文件由 AI 生成，用于生成测试数据与验证程序正确性，
//       请在课程设计报告中按 AI 使用规则如实声明。
// ============================================================
#include <cstdio>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <fstream>

#include "EquipementManager.hpp"
#include "FileManager.hpp"
#include "Multimeter.hpp"
#include "Oscilloscope.hpp"
#include "SignalGenerator.hpp"

// 生成一个随机且唯一的设备名称（3 位随机前缀 + 序号，保证唯一）
static std::string randomName(int idx, std::mt19937& rng) {
    static const char* L = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string s;
    for (int i = 0; i < 3; ++i) s += L[rng() % 26];
    char buf[16];
    std::snprintf(buf, sizeof(buf), "_%03d", idx);
    return s + buf;
}

// 生成一个随机的借用人姓名
static std::string randomPerson(std::mt19937& rng) {
    static const char* surnames[] = {"张", "李", "王", "刘", "陈", "杨", "赵", "黄", "周", "吴"};
    static const char* given[]    = {"伟", "芳", "娜", "敏", "静", "强", "磊", "军", "洋", "勇"};
    return std::string(surnames[rng() % 10]) + given[rng() % 10];
}

// 统计文件中非空行数（用于校验保存结果）
static int countFileLines(const std::string& filename) {
    std::ifstream in(filename.c_str());
    int n = 0;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) ++n;
    }
    return n;
}

int main() {
    // 日期格式为 日/月/年（dd/mm/yyyy）
    const std::string today    = "28/11/2026";
    const std::string dataFile = "devices.txt";

    std::mt19937 rng(20261128u);
    EquipementManager mgr;

    const int total = 1000;
    int loanedCount     = 0;
    int expectedOverdue = 0;   // 生成阶段按规则统计的“预期逾期人数”
    std::string knownName;     // 记录一个真实存在的名称，供“按名称查询”使用

    // ---------- 测试0：生成 1000 台随机设备（含完整信息） ----------
    for (int i = 0; i < total; ++i) {
        std::string name   = randomName(i, rng);
        Status status      = static_cast<Status>(rng() % 4);

        Equipment* e = nullptr;
        int t = rng() % 3;
        if (t == 0) {
            // 万用表：测量精度 0.01 ~ 0.50
            e = new Multimeter(0.01 * (1 + rng() % 50));
        } else if (t == 1) {
            // 示波器：带宽 20 ~ 419 MHz，通道数 2 ~ 4
            e = new Oscilloscope(static_cast<float>(20 + rng() % 400), 2 + rng() % 3);
        } else {
            // 信号发生器：频率范围、波形类型
            double minF = 1 + rng() % 1000;
            double maxF = minF + 1000 + rng() % 100000;
            Waveform wf = static_cast<Waveform>(rng() % 8);
            e = new SignalGenerator(minF, maxF, wf);
        }

        e->num_    = i;          // 设备编号
        e->name_   = name;       // 名称（唯一）
        e->status_ = status;

        if (status == Status::Loaned) {
            ++loanedCount;
            e->borrow_person_ = randomPerson(rng);
            int day = 1 + rng() % 28;              // 2026/11 内随机借出日期
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%02d/11/2026", day);
            e->borrow_date_ = buf;
            // 28 号当天往前数，超过 7 天（即 20 号及以前借出）视为逾期
            if (day <= 20) ++expectedOverdue;
        }

        if (i == 0) knownName = name;
        mgr.add(e);
    }

    std::cout << "========== 测试0：生成随机设备 ==========\n";
    std::cout << "生成设备总数: " << total << "\n";
    std::cout << "其中借出设备: " << loanedCount << "\n";

    // ---------- 测试1：保存到文件 ----------
    std::cout << "\n========== 测试1：保存到文件 ==========\n";
    bool ok = FileManager::save_manager(dataFile, mgr);
    std::cout << (ok ? "保存成功" : "保存失败") << " -> " << dataFile << "\n";
    std::cout << "文件中的设备行数: " << countFileLines(dataFile) << "\n";

    // ---------- 测试2：模拟重启（新建管理器并从文件加载） ----------
    std::cout << "\n========== 测试2：模拟重启 ==========\n";
    EquipementManager mgr2;                 // 相当于程序重启后的全新对象
    bool loadOk = FileManager::load_to_manager(dataFile, mgr2);
    std::cout << (loadOk ? "加载成功" : "加载失败") << "\n";

    int nAvail    = static_cast<int>(mgr2.for_search_status_version(Status::Available).size());
    int nLoaned   = static_cast<int>(mgr2.for_search_status_version(Status::Loaned).size());
    int nRepair   = static_cast<int>(mgr2.for_search_status_version(Status::Repair).size());
    int nDisposed = static_cast<int>(mgr2.for_search_status_version(Status::Disposed).size());
    std::cout << "重载后统计: 在库 " << nAvail
              << ", 借出 " << nLoaned
              << ", 维修 " << nRepair
              << ", 报废 " << nDisposed
              << " (合计 " << (nAvail + nLoaned + nRepair + nDisposed) << ")\n";
    bool restartOk = (nAvail + nLoaned + nRepair + nDisposed == total) && (nLoaned == loanedCount);
    std::cout << "重启一致性校验: " << (restartOk ? "通过 ✓" : "未通过 ✗") << "\n";

    // ---------- 测试3：for_remind 统计逾期人数 ----------
    std::cout << "\n========== 测试3：for_remind 逾期提醒 ==========\n";
    int overdue = mgr2.for_remind(today);
    std::cout << "------------------------------------------\n";
    std::cout << "for_remind 返回逾期人数: " << overdue << "\n";
    std::cout << "生成阶段预期逾期人数:   " << expectedOverdue << "\n";
    std::cout << "校验: " << (overdue == expectedOverdue ? "一致 ✓" : "不一致 ✗") << "\n";

    // ---------- 测试4：按状态 / 按名称查询 ----------
    std::cout << "\n========== 测试4：按状态 / 按名称查询 ==========\n";
    std::cout << "按状态查询——在库(Available): " << nAvail << " 台\n";
    std::cout << "按状态查询——借出(Loaned):    " << nLoaned << " 台\n";
    std::cout << "按状态查询——维修(Repair):    " << nRepair << " 台\n";
    std::cout << "按状态查询——报废(Disposed):  " << nDisposed << " 台\n";

    Equipment* found = mgr2.for_search_name_version(knownName);
    std::cout << "按名称查询 \"" << knownName << "\": "
              << (found ? "找到" : "未找到") << "\n";
    if (found) {
        std::cout << "该设备详细信息（多态 display）：\n";
        found->display();
    }

    // ---------- 测试5：按类型查询 ----------
    std::cout << "\n========== 测试5：按类型查询 ==========\n";
    std::cout << "万用表(Multimeter):        " << mgr2.for_search_type_version(std::string("Multimeter")).size() << " 台\n";
    std::cout << "示波器(Oscilloscope):      " << mgr2.for_search_type_version(std::string("Oscilloscope")).size() << " 台\n";
    std::cout << "信号发生器(SignalGenerator): " << mgr2.for_search_type_version(std::string("SignalGenerator")).size() << " 台\n";

    // ---------- 测试6：借用 / 归还 / 删除（覆盖 BST 的 pop 逻辑） ----------
    std::cout << "\n========== 测试6：借用 / 归还 / 删除 ==========\n";
    {
        auto availVec = mgr2.for_search_status_version(Status::Available);
        if (!availVec.empty()) {
            Equipment* t = availVec[0];
            std::string tname = t->name_;
            int a0 = (int)availVec.size();
            int l0 = (int)mgr2.for_search_status_version(Status::Loaned).size();

            mgr2.borrow(t, "测试员", "20/11/2026");
            int a1 = (int)mgr2.for_search_status_version(Status::Available).size();
            int l1 = (int)mgr2.for_search_status_version(Status::Loaned).size();
            bool borrowOk = (t->status_ == Status::Loaned) && (a1 == a0 - 1) && (l1 == l0 + 1);
            std::cout << "借出: 在库 " << a0 << "->" << a1
                      << ", 借出 " << l0 << "->" << l1
                      << "  -> " << (borrowOk ? "通过 ✓" : "失败 ✗") << "\n";

            mgr2.give_back(t);
            int a2 = (int)mgr2.for_search_status_version(Status::Available).size();
            int l2 = (int)mgr2.for_search_status_version(Status::Loaned).size();
            bool retOk = (t->status_ == Status::Available) && (a2 == a0) && (l2 == l0)
                         && t->borrow_person_.empty() && t->borrow_date_.empty();
            std::cout << "归还: 在库 " << a1 << "->" << a2
                      << ", 借出 " << l1 << "->" << l2
                      << "  -> " << (retOk ? "通过 ✓" : "失败 ✗") << "\n";

            mgr2.remove(t);
            int a3 = (int)mgr2.for_search_status_version(Status::Available).size();
            Equipment* gone = mgr2.for_search_name_version(tname);
            bool remOk = (a3 == a0 - 1) && (gone == nullptr);
            std::cout << "删除: 在库 " << a2 << "->" << a3
                      << ", 再按名称查询 \"" << tname << "\" -> "
                      << (gone ? "仍存在" : "已删除")
                      << "  -> " << (remOk ? "通过 ✓" : "失败 ✗") << "\n";
        }
    }

    std::cout << "\n========== 测试完成 ==========\n";
    // 注：测试程序退出时由操作系统回收内存，未显式 delete（测试用途）。
    return 0;
}
