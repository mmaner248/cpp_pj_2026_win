#include <Equipment.hpp>
#pragma once
enum class Waveform : std::uint8_t {Sine, Square, Triangle, Sawtooth, Pulse, Noise, DC, Arbitrary};
inline std::string tostring(Waveform Wf);
class SignalGenerator:public Equipment
{
protected:
    struct FrequencyRange{
        double maxfrequecy_;
        double minfrequecy_;
    };
    FrequencyRange frequency_range_;
    Waveform waveform_;
    void display() const override;
    std::string toFileString() const override;
public:
    SignalGenerator(){device_type = "SignalGenerator";}
    SignalGenerator(double minf, double maxf, Waveform wf){frequency_range_.minfrequecy_ = minf; frequency_range_.maxfrequecy_ = maxf; waveform_ = wf; device_type = "SignalGenerator";}
    friend class FileManager;
};
inline void SignalGenerator:: display() const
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
    <<"minfrequency:" << this->frequency_range_.minfrequecy_ <<"\n"
    <<"maxfrequency:" << this->frequency_range_.maxfrequecy_ <<"\n"
    <<"Waveform:" << tostring(this->waveform_) <<"\n";
}
inline std::string SignalGenerator::toFileString() const
{
    std::string status = "";
    if (this->status_ == Status::Available) status = "Available";
    else if (this->status_ == Status::Loaned) status = "Loaned";
    else if (this->status_ == Status::Repair) status = "Repair";
    else status = "Disposed";
    return "SignalGenerator"+std::to_string(this->num_) + "|" + this->name_ + "|" + status + "|" +this->borrow_person_
    + "|" + this->borrow_date_ + "|" + std::to_string(this->frequency_range_.minfrequecy_) 
    + "|" +std::to_string(this->frequency_range_.maxfrequecy_) + "|" + tostring(this->waveform_);
}

inline std::string tostring(Waveform Wf){
    switch (Wf)
    {
        case Waveform::Sine:        return "Sine";
        case Waveform::Square:      return "Square";
        case Waveform::Triangle:    return "Triangle";
        case Waveform::Sawtooth:    return "Sawtooth";
        case Waveform::Pulse:       return "Pulse";
        case Waveform::Noise:       return "Noise";
        case Waveform::DC:          return "DC";
        case Waveform::Arbitrary:   return "Arbitrary";
    }
    return "Arbitrary";   
}