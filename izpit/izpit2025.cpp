#include <iostream>
#include <string>
#include <vector>
#include <fstream>

class Entry{
    public:
        virtual size_t size() const = 0;
        virtual std::string name() const = 0;
        virtual Entry *clone() const = 0;
        virtual void toCSV(std::ostream &os, std::string current_path) const = 0;
        virtual ~Entry() = default;
};
class Note : public Entry{
    private:
        std::string filename;
        std::string content;
    public:
    Note(const std::string& c, std::string f) : content(c), filename(f){}
    size_t size() const override{
       return content.size();
    }
    std::string name() const override{
        return filename;
    }
    void toCSV(std::ostream& os, std::string current_path)const override{
        os << current_path << "To CSV: " << filename << "F" << content;
    }
    Entry* clone() const override {
        return new Note(*this);
    }
};
class Directory : public Entry {
    std::string dir_name;
    std::vector<Entry *> entries;
    public:
    Directory(std::vector<Entry*> en, std::string d) : entries(en), dir_name(d){}
    Entry* clone() const override{
        return new Directory(*this);
    }
    ~Directory(){
        for(Entry* e : entries){
            delete e;
        }
    }
    Directory(const Directory& other) : dir_name(other.dir_name) {
        for (Entry* e : other.entries) {
            this->entries.push_back(e->clone()); 
        }
    }
    void toCSV(std::ostream& os, std::string current_path) const override{
        std::string new_path = current_path + "\\" + dir_name;
        os << new_path << ",,D,\n"; 
        for (const Entry* e : entries) {
            e->toCSV(os, new_path);
        }
    }
    size_t size() const override{
        size_t total;
        for(auto* e : entries){
            total += e->size();
        }
        return total;
    }
    void addEntry(Entry* entry){
        if(entry != nullptr){
            entries.push_back(entry);
        }
    }
    std::string name() const override{
        return dir_name;
    }
};
int main(){
    Directory* root = new Directory(std::vector<Entry*>(), "root");

    Directory* messages = new Directory(std::vector<Entry*>(), "messages");
    root->addEntry(messages);


    Directory* jokes = new Directory(std::vector<Entry*>(), "jokes");
    messages->addEntry(jokes);


    Note* joke1 = new Note("Two C++ programmers walk into a bar...", "programmers");
    jokes->addEntry(joke1);

    
    Note* todo = new Note("1. Kupete hliab\n2. Nauchete OOP", "todo_list");
    root->addEntry(todo);


    std::cout << "=== INFORMACIA ZA FAILOVATA SISTEMA ===" << std::endl;
    std::cout << "Ime na krena: " << root->name() << std::endl;
    std::cout << "Obsht razmer на sistemata: " << root->size() << " simvola." << std::endl;
    std::cout << "---------------------------------------\n" << std::endl;

    std::cout << "=== REZULTAT V CSV FORMAT (NA EKRANA) ===" << std::endl;
    root->toCSV(std::cout, ""); 
    std::cout << "---------------------------------------\n" << std::endl;

    std::ofstream file("notebook.csv");
    if (file.is_open()) {
        root->toCSV(file, "");
        file.close();
        std::cout << "[Uspeh] Failovata sistema beshe zapisana v 'notebook.csv'!" << std::endl;
    } else {
        std::cout << "[Greshka] Ne muha da se otvori fail za zapis." << std::endl;
    }

    std::cout << "\n=== TEST NA CLONE ===" << std::endl;
    Entry* cloned_system = root->clone();
    std::cout << "Razmer na kloniranata sistema: " << cloned_system->size() << " simvola." << std::endl;


    delete root;
    delete cloned_system;

    return 0;

}
