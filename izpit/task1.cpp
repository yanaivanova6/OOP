#include <iostream>
#include <vector>
#include <string>
#include <fstream>

class LibraryItem{
    protected:
        std::string title;
        int year;
        int id;
    public:
        LibraryItem(std::string t, int y, int i) : title(t), year(y), id(i) {}

        virtual ~LibraryItem() = default;
        virtual LibraryItem* clone() {
            return new LibraryItem(*this);
        }
        int getId() const{
            return id;
        }
        int getYear() const {
            return year;
        }
        std::string getTitle() const{
            return title;
        }
        virtual void print(std::ostream& os) const{
            os << "ID: " << id << "Year: " << year << "Title: " << title;
        }
        virtual void serialize(std::ostream& os) const{
            size_t len = title.size();
            os.write((const char*)&len, sizeof(len));
            os.write(title.data(), len);

            os.write((const char *)&year, sizeof(year));
            os.write((const char *)&id, sizeof(id));
        }
        virtual void deserialize(std::istream& is){
            size_t len = 0;
            is.read((char *)&len, sizeof(len));
            title.resize(len);
            is.read(&title[0], len); 
        
            is.read((char*)&year, sizeof(year));
            is.read((char*)&id, sizeof(id));

        }
};
class Book : public LibraryItem{
    private:
    std::string author;
    std::string isbn;
    int pages;
    public:
    Book()
        : LibraryItem("", 0, 0), author(""), isbn(""), pages(0) {}
    Book(std::string t, int y, int i, std::string a, std::string is, int p)
    : LibraryItem(t, y, i), author(a), isbn(is), pages(p) {}
    LibraryItem* clone() const{
        return new Book(*this);
    }
    void print(std::ostream& os) const override{
        LibraryItem::print(os);
        os << "Author: " << author << "ISBN: " << isbn << "Pages:" << pages;
    }
    void serialize(std::ostream& os) const override {
        int type = 1; // Код за книга
        os.write((const char*)&type, sizeof(type));
        LibraryItem::serialize(os);
        
        // Сериализация на автор
        size_t authLen = author.size();
        os.write((const char*)&authLen, sizeof(authLen));
        os.write(author.data(), authLen);
        
        // Сериализация на ISBN
        size_t isbnLen = isbn.size();
        os.write((const char*)&isbnLen, sizeof(isbnLen));
        os.write(isbn.data(), isbnLen);
        
        os.write((const char*)&pages, sizeof(pages));
    }

    void deserialize(std::istream& is) override {
        LibraryItem::deserialize(is);
        
        size_t authLen = 0;
        is.read((char*)&authLen, sizeof(authLen));
        author.resize(authLen);
        is.read(&author[0], authLen);
        
        size_t isbnLen = 0;
        is.read((char*)&isbnLen, sizeof(isbnLen));
        isbn.resize(isbnLen);
        is.read(&isbn[0], isbnLen);
        
        is.read((char*)&pages, sizeof(pages));
    }
};
class Magazine : public LibraryItem{
    private:
        int edition;
        int issue;
    public:
        Magazine() : LibraryItem("", 0, 0), edition(0), issue(0){}
        Magazine(std::string t, int y, int i, int e, int issue) 
        : LibraryItem(t, y, i), edition(e), issue(issue){}
        LibraryItem* clone() const {
            return new Magazine(*this);
        }
        void print(std::ostream& os) const override{
            LibraryItem::print(os);
            os << "Edition: " << edition << "Issue: " << issue;
        }
        void serialize(std::ostream& os) const override{
            int type = 2;
            os.write((const char *)&type, sizeof(type));
            LibraryItem::serialize(os);
            os.write((const char *)&edition, sizeof(edition));
            os.write((const char *)&issue, sizeof(issue));
        }
        void deserialize(std::istream& is) override{
            LibraryItem::deserialize(is);
            is.read((char *)&edition, sizeof(edition));
            is.read((char *)&issue, sizeof(issue));
        }
};
class DVD : public LibraryItem{
    private:
        std::string director;
        int duration;
    public:
    DVD() : LibraryItem("", 0, 0), director(""), duration(0){}
    DVD(std::string t, int y, int i, std::string d, int dur) 
    : LibraryItem(t, y, i), director(d) ,duration(dur){}
    LibraryItem* clone() const{
        return new DVD(*this);
    }
    void print(std::ostream& os) const override{
        LibraryItem::print(os);
        os << "Director: " << director << "Duration: " << duration;
    }
    void serialize(std::ostream& os) const override{
        int type = 3;
        os.write((const char *)&type, sizeof(type));
        LibraryItem::serialize(os);
        size_t dirLen = director.size();
        os.write((const char *)&dirLen, sizeof(dirLen));
        os.write(director.data(), dirLen);

        os.write((const char *)&duration, sizeof(duration));

    }
    void deserialize(std::istream& is) override {
        LibraryItem::deserialize(is);
        size_t dirLen = 0;
        is.read((char*)&dirLen, sizeof(dirLen));
        director.resize(dirLen);
        is.read(&director[0], dirLen);
        is.read((char *)&duration, sizeof(duration));
    }
};
class LibraryItemFactory {
public:
    static LibraryItem* create(int type) {
        switch (type) {
        case 1: return new Book();
        case 2: return new Magazine();
        case 3: return new DVD();
        default: return nullptr;
        }
    }
};
class Library{
    
};