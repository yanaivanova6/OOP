#include <iostream>
#include <cstring>
#include <functional>
class Book{
private:
    char *title;
    char *author;
    size_t year;
    char isbn[20];
public: 
Book() : title(nullptr), author(nullptr), year(0){
    isbn[0] = '\0';
}
Book(const char* t, const char* a, size_t y, const char* i){
    title = new char[strlen(t) + 1];
    strcpy(title, t);
    author = new char[strlen(a) + 1];
    strcpy(author, a);
    year = y;
    strncpy(isbn, i, 19);
    isbn[19] = '\0';
}
~Book(){
    delete[] title;
    delete[] author;
}
Book(const Book& other){
    title = new char[strlen(other.title) + 1];
    strcpy(title, other.title);
    author = new char[strlen(other.author) + 1];
    strcpy(author, other.author);
    year = other.year;
    strcpy(isbn, other.isbn);
}
Book& operator=(const Book& other){
    if(this != &other){
        delete[] title;
        delete[] author;
        title = new char[strlen(other.title) + 1];
        strcpy(title, other.title);
        author = new char[strlen(other.author) + 1];
        strcpy(author, other.author);
        year = other.year;
        strcpy(isbn, other.isbn);
    }
    return *this;
}
const char* getIsbn() const{
    return isbn;
}
const int getYear() const{
    return year;
}
const char* getTitle() const{
    return title;
}
void print() const{
    std::cout << "[" << isbn << "]" << title << author << year;
}

};
class Library{
private:
    Book *books;
    int capacity;
    int currentSize;

    void resize() {
        capacity = (capacity == 0) ? 2 : capacity * 2;
        Book* newBooks = new Book[capacity];
        for (int i = 0; i < currentSize; i++){
            newBooks[i] = books[i];
        }
        delete[] books;
        books = newBooks;
    }
public:
Library() : capacity(0), currentSize(0), books(nullptr) {}
~Library() {
    delete[] books;
}
Library(const Library& other){
    capacity = other.capacity;
    currentSize = other.currentSize;
    books = new Book[capacity];
    for (int i = 0; i < currentSize; i++){
        books[i] = other.books[i];
    }
} 
Library& operator=(const Library& other){
    if(this != &other){
        delete[] books;
        capacity = other.capacity;
        currentSize = other.currentSize;
        books = new Book[capacity];
        for (int i = 0; i < currentSize; i++){
        books[i] = other.books[i];
       }
    }
    return *this;
}
void addBook(const Book& b){
    if(currentSize >= capacity) resize();
    books[currentSize++] = b;
} 
void filterBooks(std::function<bool(const Book&)> predicate) const{
    for (int i = 0; i < currentSize; i++){
        if(predicate(books[i])) {
            books[i].print();
        }
    }
}
void printAll() const {
    for (int i = 0; i < currentSize; i++){
        books[i].print();
    }
}
};
int main(){
    Library myLibrary;
    myLibrary.addBook(Book("The Hobbit", "J.R.R.Tolken", 1937, "123-ABC"));
    myLibrary.addBook(Book("1984", "George Orwell", 1942, "173-ADW"));
    myLibrary.addBook(Book("Harry Potter", "J.K.Rowling", 2000, "190-WRE"));

    myLibrary.printAll();

    myLibrary.filterBooks([](const Book &b)
                          { return b.getYear() > 1940; });

    return 0;
}
