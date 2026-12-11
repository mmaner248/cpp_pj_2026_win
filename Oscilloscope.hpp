#include <Equipment.hpp>
#pragma once
class Oscilloscope:public Equipment
{
protected:
    float bindwidth_;
    int channelnum_;
    void display() const override;
    std::string toFileString() const override;
public:
    Oscilloscope(){device_type = "Oscilloscope";}
    Oscilloscope(float bindwidth,int channelnum):bindwidth_(bindwidth),channelnum_(channelnum){device_type = "Oscilloscope";}
    friend class FileManager;
};
inline void Oscilloscope:: display() const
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
    <<"bindwidth:" << this->bindwidth_ <<"\n"
    <<"channelnum:" << this->channelnum_ <<"\n";
}
inline std::string Oscilloscope::toFileString() const
{
    std::string status = "";
    if (this->status_ == Status::Available) status = "Available";
    else if (this->status_ == Status::Loaned) status = "Loaned";
    else if (this->status_ == Status::Repair) status = "Repair";
    else status = "Disposed";
    return "Oscilloscope"+std::to_string(this->num_) + "|" + this->name_ + "|" + status + "|" +this->borrow_person_
    + "|" + this->borrow_date_ + "|" + std::to_string(this->bindwidth_) + "|" +std::to_string(this->channelnum_);
}