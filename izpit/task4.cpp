#include <iostream>
#include <string>

struct ReportEntry{
    std::string value;
    std::string key;
};
class Report{
    private:
        std::string title;
        ReportEntry *entries;
        int size;
        int capacity;

        void resize(){
            capacity = (capacity == 0) ? 4 : capacity * 2;
            ReportEntry* newEntries = new ReportEntry[capacity];
            for (int i = 0; i < size; i++){
                newEntries[i] = entries[i];
            }
            delete[] entries;
            entries = newEntries;
        }
        void copy(const Report& other) {
            title = other.title;
            size = other.size;
            capacity = other.capacity;
            entries = new ReportEntry[capacity];
            for (int i = 0; i < size; i++){
                entries[i] = other.entries[i];
            }
        }
        void free(){
            delete[] entries;
        }
    public:
    Report(const std::string& t = " ") : title(t), size(0), capacity(0), entries(nullptr){}

    Report(const Report& other){
        copy(other);
    }
    ~Report() {
        free();
    }
    Report& operator=(const Report& other){
        if(this != &other){
            free();
            copy(other);
        }
        return *this;
    }
    void addEntry(const std::string& key, const std::string& value){
        if(size >= capacity){
            resize();
        }
        entries[size++] = {key, value};
    }
    std::string getTitle() const{
        return title;
    }
    int getSize() const{
        return size;
    }
    ReportEntry getEntry(int idx) const {
        return entries[idx];
    }
};
class ExportStrategy{
    public:
        virtual ~ExportStrategy() = default;
        virtual void exportData(const Report& report) const = 0;
};
class CSVExporter : public ExportStrategy {
    void exportData(const Report& report) const override {
        std::cout << "CSV report: " << report.getTitle();
        for (int i = 0; i < report.getSize(); i++){
            ReportEntry entry = report.getEntry(i);
            std::cout << "\"" << entry.key << "\",\"" << entry.value << "\"\n";
        }
    }
};
class HTMLExporter : public ExportStrategy {
    public:
    void exportData(const Report& report) const override{
        std::cout << "HTML report: " << report.getTitle();
        for (int i = 0; i < report.getSize(); i++){
            ReportEntry entry = report.getEntry(i);
            std::cout << "  <tr><td>" << entry.key << "</td><td>" << entry.value << "</td></tr>\n";
        }
    }
};
class JSONExporter : public ExportStrategy{
    public:
    void exportData(const Report& report) const override {
        std::cout << "JSON report: " << report.getTitle();
        for (int i = 0; i < report.getSize(); i++){
            ReportEntry entry = report.getEntry(i);
            std::cout << "    { \"" << entry.key << "\": \"" << entry.value << "\" }";
            if (i < report.getSize() - 1) std::cout << ",";
            std::cout << "\n";
        }
    }
};
class ReportValidator {
public:
    static bool isValid(const Report& report) {
        if (report.getTitle().empty()) {
            std::cout << "Error\n";
            return false;
        }
        if (report.getSize() == 0) {
            std::cout << "Error\n";
            return false;
        }
        return true;
    }
};
class ReportService{
    private:
        ExportStrategy *strategy;
    public:
    ReportService(ExportStrategy* s = nullptr) : strategy(s){}

    void setStrategy(ExportStrategy* newStrategy) {
        strategy = newStrategy;
    }
    void process(const Report& report){
        if (!ReportValidator::isValid(report)) {
            std::cout << "Service\n";
            return;
        }

        if (strategy == nullptr) {
            std::cout << "Service\n";
            return;
        }

        strategy->exportData(report);
    }
};
int main(){
    Report myReport("My monthly report");
    myReport.addEntry("Income", "5000BGN");
    myReport.addEntry("Expenses", "1200BGN");
    myReport.addEntry("Profit", "3800BGN");

    CSVExporter csv;
    HTMLExporter html;
    JSONExporter json;

    ReportService service(&csv);
    service.process(myReport);
    service.setStrategy(&html);
    service.process(myReport);
    service.setStrategy(&json);
    service.process(myReport);

    Report brokenReport(""); 
    service.process(brokenReport);

    return 0;
}