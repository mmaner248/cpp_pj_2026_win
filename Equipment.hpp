#pragma once
#include <string>
#include <iostream>
#include <cstdio>
#include <cstdint>

enum class Status : std::uint8_t {
    Available, Loaned, Repair, Disposed
};

inline std::string tostring(Status s)
{
    switch (s)
    {
    case Status::Available: return "Available";
    case Status::Loaned:    return "Loaned";
    case Status::Repair:    return "Repair";
    default:                return "Disposed";
    }
}

class Equipment
{
public:
    Status status_;
    int num_;
    std::string name_;
    std::string borrow_person_;
    std::string borrow_date_;
    std::string device_type;
    virtual void display() const = 0;
    virtual std::string toFileString() const = 0;
    virtual ~Equipment() = default;
};
