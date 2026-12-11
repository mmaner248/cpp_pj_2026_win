#include <EquipementManager.hpp>
#include <fstream>
#include <memory>
#include <Multimeter.hpp>
#include<Oscilloscope.hpp>
#include<SignalGenerator.hpp>
#pragma once
class FileManager
{
public:
    static bool saveAll(const std::string& filename,
                        const std::vector<Equipment*>& devices)
    {
        std::ofstream out(filename.c_str());
        if (!out) return false;

        for (Equipment* e : devices) {
            if (e != nullptr) {
                out << e->toFileString() << '\n';
            }
        }
        return out.good();
    }
    static bool save_manager(const std::string& filename,
                            const EquipementManager& mgr)
    {
        std::vector<Equipment*> all;
        collect(mgr.available_.root_, all);
        collect(mgr.loaned_.root_, all);
        collect(mgr.repair_.root_, all);
        collect(mgr.disposed_.root_, all);
        return saveAll(filename, all);
    }
    static bool save_loaned_list(const std::string& filename,
                               const EquipementManager& mgr)
    {
        std::vector<Equipment*> loaned;
        collect(mgr.loaned_.root_, loaned);
        return saveAll(filename, loaned);
    }
    static std::vector<Equipment*> load_all(const std::string& filename)
    {
        std::vector<Equipment*> result;
        std::ifstream in(filename.c_str());
        if (!in) return result;

        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();   
            }
            if (line.empty()) continue;

            Equipment* e = parseLine(line);
            if (e != nullptr) {
                result.push_back(e);
            }
        }
        return result;
    }
    static bool load_to_manager(const std::string& filename,
                              EquipementManager& mgr)
    {
        std::ifstream in(filename.c_str());
        if (!in) return false;
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) continue;

            Equipment* e = parseLine(line);
            if (e != nullptr) {
                mgr.add(e);       
            }
        }
        return true;
    }
private:
    static void collect(Node* n, std::vector<Equipment*>& out)
    {
        if (n == nullptr) return;
        out.push_back(n->equip);
        collect(n->left, out);
        collect(n->right, out);
    }
    static std::vector<std::string> split(const std::string& s, char delim)
    {
        std::vector<std::string> out;
        std::string cur;
        for (char c : s) {
            if (c == delim) {
                out.push_back(cur);
                cur.clear();
            } else {
                cur.push_back(c);
            }
        }
        out.push_back(cur);
        return out;
    }
    static bool to_int(const std::string& s, int& v)
    {
        try {
            std::size_t pos = 0;
            v = std::stoi(s, &pos);
            return pos == s.size();
        } catch (...) {
            return false;
        }
    }
    static bool to_double(const std::string& s, double& v)
    {
        try {
            std::size_t pos = 0;
            v = std::stod(s, &pos);
            return pos == s.size();
        } catch (...) {
            return false;
        }
    }
    static bool parse_status(const std::string& s, Status& st)
    {
        if (s == "Available") { st = Status::Available; return true; }
        if (s == "Loaned")    { st = Status::Loaned;    return true; }
        if (s == "Repair")    { st = Status::Repair;    return true; }
        if (s == "Disposed")  { st = Status::Disposed;  return true; }
        return false;
    }
    static bool parse_waveform(const std::string& s, Waveform& wf)
    {
        if (s == "Sine")       { wf = Waveform::Sine;       return true; }
        if (s == "Square")     { wf = Waveform::Square;     return true; }
        if (s == "Triangle")   { wf = Waveform::Triangle;   return true; }
        if (s == "Sawtooth")   { wf = Waveform::Sawtooth;   return true; }
        if (s == "Pulse")      { wf = Waveform::Pulse;      return true; }
        if (s == "Noise")      { wf = Waveform::Noise;      return true; }
        if (s == "DC")         { wf = Waveform::DC;         return true; }
        if (s == "Arbitrary")  { wf = Waveform::Arbitrary;  return true; }
        return false;
    }
    static bool parse_type_and_num(const std::string& field,
                                std::string& type,
                                int& num)
    {
        const std::string types[] = {
            "SignalGenerator",
            "Oscilloscope",
            "Multimeter"
        };

        for (const std::string& t : types) {
            if (field.compare(0, t.size(), t) == 0) {
                type = t;
                std::string numStr = field.substr(t.size());
                return to_int(numStr, num);
            }
        }
        return false;
    }
    static Equipment* parseLine(const std::string& line)
    {
        std::vector<std::string> f = split(line, '|');
        if (f.size() < 5) return nullptr;
        std::string type;
        int num = 0;
        if (!parse_type_and_num(f[0], type, num)) return nullptr;
        Status st;
        if (!parse_status(f[2], st)) return nullptr;
        Equipment* e = nullptr;
        if (type == "Multimeter") {
            if (f.size() < 6) return nullptr;
            double accuracy = 0.0;
            if (!to_double(f[5], accuracy)) return nullptr;
            Multimeter* m = new Multimeter();
            m->accuracy_ = accuracy;
            e = m;
        }
        else if (type == "Oscilloscope") {
            if (f.size() < 7) return nullptr;
            double bw = 0.0;
            int channel = 0;
            if (!to_double(f[5], bw) || !to_int(f[6], channel)) return nullptr;
            Oscilloscope* o = new Oscilloscope();
            o->bindwidth_ = static_cast<float>(bw);
            o->channelnum_ = channel;
            e = o;
        }
        else if (type == "SignalGenerator") {
            if (f.size() < 8) return nullptr;
            double minF = 0.0;
            double maxF = 0.0;
            Waveform wf;
            if (!to_double(f[5], minF) ||
                !to_double(f[6], maxF) ||
                !parse_waveform(f[7], wf)) {
                return nullptr;
            }
            SignalGenerator* s = new SignalGenerator();
            s->frequency_range_.minfrequecy_ = minF;
            s->frequency_range_.maxfrequecy_ = maxF;
            s->waveform_ = wf;
            e = s;
        }
        else {
            return nullptr;
        }
        e->num_ = num;
        e->name_ = f[1];
        e->status_ = st;
        e->borrow_person_ = f[3];
        e->borrow_date_ = f[4];
        return e;
    }
};