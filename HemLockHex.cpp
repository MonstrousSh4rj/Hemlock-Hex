#include "HemLockHex.h"
const int evidenceType = 4;
const int eventType = 7;
const string fileHeader = "RedThread1";
string readText(string prompt)
{
    string value;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, value))
        {
            cout << "\nInput ended. Unsaved changes were discarded.\n";
            exit(0);
        }
        for (int i = 0; i < (int)value.size(); i++)
        {
            if (value[i] != ' ' && value[i] != '\t')
            {
                return value;
            }
        }
        cout << "Enter a non-empty value.\n";
    }
}
int readNumber(string prompt, int low, int high)
{
    while (true)
    {
        string input = readText(prompt);
        int number = 0;
        for (int i = 0; i < (int)input.size(); i++)
        {
            if (input[i] < '0' || input[i] > '9')
            {
                number = high + 1;
                break;
            }
            number = number * 10 + input[i] - '0';
            if (number > high)
            {
                break;
            }
        }
        if (number >= low && number <= high)
        {
            return number;
        }
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}
string category(int type)
{
    const string names[] = { "All", "Victim", "Suspect", "Witness",
                            "Evidence", "Location", "Observation", "Event" };
    return names[type];
}
bool isValidDateTime(const string& value)
{
    if (value.size() != 16 || value[4] != '-' || value[7] != '-' || value[10] != ' ' ||
        value[13] != ':')
    {
        return false;
    }
    int part[5] = {};
    int index = 0;
    for (int i = 0; i < 16; i++)
    {
        if (i == 4 || i == 7 || i == 10 || i == 13)
        {
            index++;
        }
        else
        {
            if (value[i] < '0' || value[i] > '9')
            {
                return false;
            }
            part[index] = part[index] * 10 + value[i] - '0';
        }
    }
    int year = part[0];
    int month = part[1];
    int day = part[2];
    int hour = part[3];
    int minute = part[4];
    if (year == 0 || month < 1 || month > 12)
    {
        return false;
    }
    int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
    {
        days[2]++;
    }
    if (day < 1 || day > days[month])
    {
        return false;
    }
    return hour < 24 && minute < 60;
}
Note::Note(const string& value) : text(nullptr)
{
    setText(value);
}
Note::Note(const Note& other) : text(nullptr)
{
    setText(other.text);
}
Note& Note::operator=(const Note& other)
{
    if (this != &other)
    {
        setText(other.text);
    }
    return *this;
}
Note::~Note()
{
    delete[] text;
}
void Note::setText(const string& value)
{
    char* copy = new char[value.size() + 1];
    for (int i = 0; i < (int)value.size(); i++)
    {
        copy[i] = value[i];
    }
    copy[value.size()] = '\0';
    delete[] text;
    text = copy;
}
const char* Note::getText() const
{
    return text;
}
int Record::count = 0;
Record::Record(int id, int type, string name, string description)
    : id(id), name(name), details(description), type(type)
{
    count++;
}
Record::~Record()
{
    count--;
}
int Record::getId() const
{
    return id;
}
int Record::getCount()
{
    return count;
}
void Record::showLabel() const
{
    cout << "[" << getId() << " " << name << "]";
}
void Record::show() const
{
    showLabel();
    cout << "  " << category(type) << " | " << details.getText() << "\n";
}
TimedRecord::TimedRecord(int id, string name, string description, string time)
    : Record(id, eventType, name, description), time(time)
{
}
string TimedRecord::getTime() const
{
    return time;
}
void TimedRecord::show() const
{
    Record::show();
    cout << "    When: " << time << "\n";
}
LocatedRecord::LocatedRecord(int id, string name, string description, string place)
    : Record(id, evidenceType, name, description), place(place)
{
}
string LocatedRecord::getPlace() const
{
    return place;
}
void LocatedRecord::show() const
{
    Record::show();
    cout << "    Found at: " << place << "\n";
}
Event::Event(int id, string name, string description, string time, string place)
    : Record(id, eventType, name, description), TimedRecord(id, name, description, time),
    LocatedRecord(id, name, description, place)
{
}
void Event::show() const
{
    TimedRecord::show();
    cout << "    Where: " << place << "\n";
}
Connection::Connection() : from(0), to(0)
{
}
Connection::Connection(int from, int to, string relation) : from(from), to(to), relation(relation)
{
}
bool touches(const Connection& link, int id)
{
    return link.from == id || link.to == id;
}
CaseFile::CaseFile(string title) : size(0), linkCount(0), title(title)
{
}
CaseFile::~CaseFile()
{
    for (int i = 0; i < size; i++)
    {
        delete records[i];
    }
}
void CaseFile::add(int type, string name, string details, string time, string place)
{
    int id = size + 1;
    if (type == eventType)
    {
        Event* event = new Event(id, name, details, time, place);
        records[size] = event;
        timeline.includeEvent(event);
    }
    else if (type == evidenceType)
    {
        records[size] = new LocatedRecord(id, name, details, place);
    }
    else
    {
        records[size] = new Record(id, type, name, details);
    }
    size++;
}
void CaseFile::list(int type) const
{
    bool found = false;
    for (int i = 0; i < size; i++)
    {
        if (type == 0 || records[i]->type == type)
        {
            records[i]->show();
            found = true;
        }
    }
    if (!found)
    {
        cout << "No matching records.\n";
    }
}
void CaseFile::board(int focus) const
{
    cout << "\nCONNECTIONS | " << title << "\n";
    bool found = false;
    for (int i = 0; i < linkCount; i++)
    {
        const Connection& link = links[i];
        if (focus != 0 && !touches(link, focus))
        {
            continue;
        }
        cout << i + 1 << ". ";
        records[link.from - 1]->showLabel();
        cout << " -- " << link.relation << " --> ";
        records[link.to - 1]->showLabel();
        cout << "\n";
        found = true;
    }
    if (!found)
    {
        cout << "No connections yet for this selection.\n";
    }
}
void CaseFile::connect()
{
    if (size < 2)
    {
        cout << "Add at least two records first.\n";
        return;
    }
    if (linkCount == maxLinks)
    {
        cout << "Connection limit reached.\n";
        return;
    }
    list();
    int from = readNumber("From ID: ", 1, size);
    int to = readNumber("To ID: ", 1, size);
    if (from == to)
    {
        cout << "Choose two different records.\n";
        return;
    }
    string label = readText("Relationship (e.g. saw): ");
    for (int i = 0; i < linkCount; i++)
    {
        if (links[i].from == from && links[i].to == to && links[i].relation == label)
        {
            cout << "Connection already exists.\n";
            return;
        }
    }
    links[linkCount] = Connection(from, to, label);
    linkCount++;
    board(from);
}
void CaseFile::removeLink()
{
    board();
    if (linkCount == 0)
    {
        return;
    }
    int index = readNumber("Remove arrow number (0 cancels): ", 0, linkCount);
    if (index == 0)
    {
        return;
    }
    for (int i = index; i < linkCount; i++)
    {
        links[i - 1] = links[i];
    }
    linkCount--;
    cout << "Arrow removed. Both records kept.\n";
}
void CaseFile::edit()
{
    list();
    if (size == 0)
    {
        return;
    }
    int id = readNumber("Record ID: ", 1, size);
    Record* item = records[id - 1];
    Note original = item->details.snapshot();
    item->details.setText(readText("Replacement description: "));
    item->show();
    int choice = readNumber("Keep change? 1 Yes  0 Undo: ", 0, 1);
    if (choice == 0)
    {
        item->details = original;
    }
}
void Timeline::includeEvent(Event* event)
{
    int pos = count;
    while (pos > 0 && entries[pos - 1]->getTime() > event->getTime())
    {
        entries[pos] = entries[pos - 1];
        pos--;
    }
    entries[pos] = event;
    count++;
}
void Timeline::show() const
{
    if (count == 0)
    {
        cout << "Add an event first.\n";
    }
    for (int i = 0; i < count; i++)
    {
        entries[i]->show();
    }
}
void CaseFile::showUnlinked() const
{
    bool found = false;
    for (int i = 0; i < size; i++)
    {
        bool linked = false;
        for (int j = 0; j < linkCount; j++)
        {
            if (touches(links[j], records[i]->getId()))
            {
                linked = true;
            }
        }
        if (!linked)
        {
            records[i]->show();
            found = true;
        }
    }
    if (!found)
    {
        cout << "No unconnected records.\n";
    }
}
bool CaseFile::save(string path) const
{
    ofstream out(path);
    out << fileHeader << '\n' << title << '\n' << size << '\n';
    for (int i = 0; i < size; i++)
    {
        Record* item = records[i];
        out << item->type << '\n' << item->name << '\n' << item->details.getText() << '\n';
        if (item->type == eventType)
        {
            out << item->getTime() << '\n';
        }
        if (item->type == evidenceType || item->type == eventType)
        {
            out << item->getPlace() << '\n';
        }
    }
    out << linkCount << '\n';
    for (int i = 0; i < linkCount; i++)
    {
        out << links[i].from << ' ' << links[i].to << '\n' << links[i].relation << '\n';
    }
    out.close();
    return !out.fail();
}
bool CaseFile::load(string path)
{
    ifstream in(path);
    if (size != 0 || linkCount != 0)
    {
        return false;
    }
    string header;
    int total;
    if (!getline(in, header) || header != fileHeader || !getline(in, title) || title.empty() ||
        !(in >> total) || total < 0 || total > maxRecords)
    {
        return false;
    }
    for (int i = 0; i < total; i++)
    {
        int type;
        string name, description, time, place;
        if (!(in >> type) || type < 1 || type > 7)
        {
            return false;
        }
        in.ignore();
        if (!getline(in, name) || !getline(in, description) || name.empty() || description.empty())
        {
            return false;
        }
        if (type == eventType && (!getline(in, time) || !isValidDateTime(time)))
        {
            return false;
        }
        if ((type == evidenceType || type == eventType) && (!getline(in, place) || place.empty()))
        {
            return false;
        }
        add(type, name, description, time, place);
    }
    if (!(in >> total) || total < 0 || total > maxLinks)
    {
        return false;
    }
    for (int i = 0; i < total; i++)
    {
        int from, to;
        string label;
        if (!(in >> from >> to) || from == to || from < 1 || to < 1 || from > size ||
            to > size)
        {
            return false;
        }
        in.ignore();
        if (!getline(in, label) || label.empty())
        {
            return false;
        }
        links[linkCount] = Connection(from, to, label);
        linkCount++;
    }
    return true;
}
int chooseCategory(bool allowAll)
{
    int firstChoice = 1;
    if (allowAll)
    {
        firstChoice = 0;
    }
    for (int i = firstChoice; i <= eventType; i++)
    {
        cout << i << "  " << category(i) << "\n";
    }
    return readNumber("Category: ", firstChoice, eventType);
}
void showMenu(const string& title, int linkCount)
{
    cout << "\nHEMLOCK HEX  |  " << title << "  |  " << Record::getCount() << " records  |  "
        << linkCount << " arrows\n";
    cout << "1  Add record             2  View by category\n";
    cout << "3  Connect clues          4  View arrow diagram\n";
    cout << "5  Remove arrow           6  Edit description\n";
    cout << "7  Event timeline         8  Unconnected records\n";
    cout << "9  Save and return        0  Leave without saving\n";
}
void CaseFile::run(string path)
{
    while (true)
    {
        showMenu(title, linkCount);
        int choice = readNumber("Select: ", 0, 9);
        switch (choice)
        {
        case 1:
        {
            if (size == maxRecords)
            {
                cout << "Case full. Maximum " << maxRecords << " records.\n";
                break;
            }
            int type = chooseCategory(false);
            string name = readText("Name or short title: ");
            string description = readText("Details, statement or observation: ");
            string time, place;
            if (type == eventType)
            {
                time = readText("Date and time (YYYY-MM-DD HH:MM): ");
                while (!isValidDateTime(time))
                {
                    cout << "Invalid date or time. Use a 24-hour clock.\n";
                    time = readText("Date and time (YYYY-MM-DD HH:MM): ");
                }
            }
            if (type == evidenceType || type == eventType)
            {
                place = readText("Place: ");
            }
            add(type, name, description, time, place);
            records[size - 1]->show();
        }
            break;
        case 2:
            list(chooseCategory(true));
            break;
        case 3:
            connect();
            break;
        case 4:
            board(readNumber("Record ID (0 for all): ", 0, size));
            break;
        case 5:
            removeLink();
            break;
        case 6:
            edit();
            break;
        case 7:
            timeline.show();
            break;
        case 8:
            showUnlinked();
            break;
        case 9:
            if (save(path))
            {
                cout << "Saved to " << path << "\n";
                return;
            }
            cout << "Save failed. Check folder permissions or disk space.\n";
            break;
        case 0:
            if (readNumber("Discard changes? 1 Yes  0 Cancel: ", 0, 1) == 1)
            {
                return;
            }
            break;
        }
    }
}
