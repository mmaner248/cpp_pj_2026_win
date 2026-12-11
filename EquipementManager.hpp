#pragma once
#include <helper.hpp>

class EquipementManager
{
protected:
    BST available_;
    BST loaned_;
    BST repair_;
    BST disposed_;
public:
    friend class FileManager;

    void add(Equipment* e){
        if (e == nullptr) return;
        if (e->status_ == Status::Available)      available_.for_insert(e);
        else if (e->status_ == Status::Loaned)    loaned_.for_insert(e);
        else if (e->status_ == Status::Repair)    repair_.for_insert(e);
        else                                      disposed_.for_insert(e);
    }

    void remove(Equipment* e){
        if (e == nullptr) return;
        if (e->status_ == Status::Available)      available_.for_pop(e);
        else if (e->status_ == Status::Loaned)    loaned_.for_pop(e);
        else if (e->status_ == Status::Repair)    repair_.for_pop(e);
        else                                      disposed_.for_pop(e);
    }

    void borrow(Equipment* e, const std::string& borrow_name, const std::string& borrow_date){
        if (e == nullptr || e->status_ != Status::Available) {
            std::cout << "sorry, not available" << '\n';
            return;
        }
        available_.for_pop(e);
        loaned_.for_insert(e);
        e->borrow_person_ = borrow_name;
        e->borrow_date_ = borrow_date;
        e->status_ = Status::Loaned;
    }

    void give_back(Equipment* e){
        if (e == nullptr || e->status_ != Status::Loaned) return;
        loaned_.for_pop(e);
        available_.for_insert(e);
        e->borrow_date_ = "";
        e->borrow_person_ = "";
        e->status_ = Status::Available;
    }

    
    int reminder(Node* n, const std::string& today){
        if (n == nullptr) return 0;
        int cnt = 0;
        if (exceeds7Days(today, n->equip->borrow_date_)) {
            std::cout << "!!! " << n->equip->borrow_person_
                      << " <- this guy is out of date,u need to send a email to warn" << '\n';
            cnt = 1;
        }
        return cnt + reminder(n->left, today) + reminder(n->right, today);
    }

    int for_remind(const std::string& today){
        return reminder(loaned_.root_, today);   // 修复：原来是 available_.root_
    }

    Equipment* for_search_name_version(const std::string& name){
        Equipment* result = available_.for_search(name);
        if (result) return result;
        result = loaned_.for_search(name);
        if (result) return result;
        result = repair_.for_search(name);
        if (result) return result;
        return disposed_.for_search(name);
    }

    std::vector<Equipment*> for_search_status_version(Status s){
        if (s == Status::Available) return BST::to_vector(available_.root_);
        if (s == Status::Loaned)    return BST::to_vector(loaned_.root_);
        if (s == Status::Repair)    return BST::to_vector(repair_.root_);
        if (s == Status::Disposed)  return BST::to_vector(disposed_.root_);
        return {};
    }

    std::vector<Equipment*> for_search_type_version(const std::string& device_type){
        auto av = BST::to_vector(available_.root_);
        auto lo = BST::to_vector(loaned_.root_);
        auto re = BST::to_vector(repair_.root_);
        auto di = BST::to_vector(disposed_.root_);
        std::vector<Equipment*> result;
        for (auto i : av) if (i->device_type == device_type) result.push_back(i);
        for (auto i : lo) if (i->device_type == device_type) result.push_back(i);
        for (auto i : re) if (i->device_type == device_type) result.push_back(i);
        for (auto i : di) if (i->device_type == device_type) result.push_back(i);
        return result;
    }
};
