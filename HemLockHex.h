#ifndef HemLockHex_H
#define HemLockHex_H
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;
const int maxRecords = 60;
const int maxLinks = 120;
string readText(string prompt);
int readNumber(string prompt, int low, int high);
string category(int type);
class Note {
    char* text;
public:
    Note(const string& value = "");
    Note(const Note& other);
    Note& operator=(const Note& other);
    ~Note();
    Note snapshot() const { return Note(*this); }
    void setText(const string& value);
    const char* getText() const;
};
class Record {
    const int id;
    static int count;
    string name;
    Note details;
    friend class CaseFile;
protected:
    int type;
public:
    Record(int id, int type, string name, string description);
    virtual ~Record();
    int getId() const;
    static int getCount();
    void showLabel() const;
    virtual string getTime() const { return ""; }
    virtual string getPlace() const { return ""; }
    virtual void show() const;
};
class TimedRecord : virtual public Record {
protected:
    string time;
public:
    TimedRecord(int id, string name, string description, string time);
    string getTime() const override;
    void show() const override;
};
class LocatedRecord : virtual public Record {
protected:
    string place;
public:
    LocatedRecord(int id, string name, string description, string place);
    string getPlace() const override;
    void show() const override;
};
class Event : public TimedRecord, public LocatedRecord {
public:
    Event(int id, string name, string description, string time, string place);
    void show() const override;
};
class Connection {
    int from, to;
    string relation;
    friend class CaseFile;
    friend bool touches(const Connection& link, int id);
public:
    Connection();
    Connection(int from, int to, string relation);
};
class Timeline {
    Event* entries[maxRecords];
    int count;
public:
    Timeline() : count(0) {}
    void includeEvent(Event* event);
    void show() const;
};
class CaseFile {
    Record* records[maxRecords];
    Timeline timeline;
    Connection links[maxLinks];
    int size, linkCount;
    string title;
    CaseFile(const CaseFile&) = delete;
    CaseFile& operator=(const CaseFile&) = delete;
    void add(int type, string name, string details, string time = "", string place = "");
    void list(int type = 0) const;
    void board(int focus = 0) const;
    void connect();
    void edit();
    void removeLink();
    void showUnlinked() const;
    bool save(string path) const;
public:
    CaseFile(string title = "");
    ~CaseFile();
    bool load(string path);
    void run(string path);
};
#endif
