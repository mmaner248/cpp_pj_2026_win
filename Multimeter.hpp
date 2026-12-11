#include <Equipment.hpp>
#pragma once
class Multimeter:public Equipment
{
protected:
    double accuracy_;
    void display() const override;
    std::string toFileString() const override;
public:
    Multimeter(){device_type = "Multimeter";}
    Multimeter(double accuracy):accuracy_(accuracy){device_type = "Multimeter";}
    Multimeter(std::string& name){name_ = name; device_type = "Multimeter";}
    friend class FileManager;
};
inline void Multimeter:: display() const
{
    std::string status = "";
    if (this->status_ == Status::Available) status = "Available";
    else if (this->status_ == Status::Loaned) status = "Loaned";
    else if (this->status_ == Status::Repair) status = "Repair";
    else status = "Disposed";
    std::cout << "num:" <<this->num_ <<"\n"
    << "name:" << this->name_ <<"\n"
    <<"status:" << status <<"\n"
    <<"borrow_person:" << this->borrow_person_ <<"\n"
    <<"borrow_date:" << this->borrow_date_ <<"\n"
    <<"measure accuracy:" << this->accuracy_ <<"\n";
}
inline std::string Multimeter::toFileString() const
{
    std::string status = "";
    if (this->status_ == Status::Available) status = "Available";
    else if (this->status_ == Status::Loaned) status = "Loaned";
    else if (this->status_ == Status::Repair) status = "Repair";
    else status = "Disposed";
    return "Multimeter"+std::to_string(this->num_) + "|" + this->name_ + "|" + status + "|" +this->borrow_person_
    + "|" + this->borrow_date_ + "|" + std::to_string(this->accuracy_);
}