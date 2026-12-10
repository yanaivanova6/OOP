#include <iostream>
#include <vector>
#include <string>

class BlockElement{
    protected:
        int width;
        int height;
        int borderWidth;
    public:
        BlockElement(int w = 0, int h = 0, int b = 0) : width(w), height(h), borderWidth(b){} 

        virtual ~BlockElement() = default;
        int area() const {
            return (width + 2 * borderWidth) * (height + 2 * borderWidth);
        }

        virtual void print() const {
            std::cout << "Width  " << width;
            std::cout << "Height  " << height;
            std::cout << "Border width  " << borderWidth;
            std::cout << "Area  " << area();
        }
};
class FormElement : virtual public BlockElement {
    private:
        std::string name;
    public:
        FormElement(int w = 0, int h = 0, int b = 0, const std::string& n = " ") :
        BlockElement(w, h, b), name(n){}

        std::string getName() const { return name; }
        void print() const override {
            BlockElement::print();
            std::cout << "Name  " << name;
        }
};
class Label : virtual public FormElement {
    private:
        std::string title;
    public:
        Label(int w = 0, int h = 0, int b = 0, const std::string& n = " ", const std::string& t  = " ") :
        BlockElement(w, h, b), FormElement(w, h, b, n), title(t){}

        std::string getTitle() const { return title; }
        void print() const override {
            FormElement::print();
            std::cout << "Title " << title;
        }
};
class Interactable : virtual public BlockElement {
    public:
        Interactable(int w = 0, int h = 0, int b = 0) : BlockElement(w, h, b){}

        virtual void interact() = 0;

        void print() const override {
            std::cout << "Interact: ";
            BlockElement::print();
        }
};
class Input : public FormElement, public Interactable {
    private:
    std::string value;

public:
    Input(int w = 0, int h = 0, int b = 0, const std::string& n = "", const std::string& val = "")
        : BlockElement(w, h, b), FormElement(w, h, b, n), Interactable(w, h, b), value(val) {}

    void interact() override {
        std::cout << "Enter value: ";
        std::cin >> value;
    }
    std::string getValue() const { return value; }

    void print() const override {
        FormElement::print(); 
        std::cout << ", Value: " << value << std::endl;
    }
};
class Form{
    private:
        std::vector<FormElement *> elements;
    public:
        Form() = default;
        void addElement(FormElement* el){
            elements.push_back(el);
        }
        std::vector<std::string> data() const {
            std::vector<std::string> values;
            for (const auto *el : elements){
                const Input *inputField = dynamic_cast<const Input *>(el);
                if(inputField != nullptr){
                    values.push_back(inputField->getValue());
                }
            }
            return values;
        }
        void print() const {
            std::cout << "Form  ";
            for(const auto* el : elements) {
                el->print();
            }
        }
};
int main() {
    Form myForm;

    Label usernameLabel(100, 20, 1, "lbl_user", "Потребител:");
    Input usernameInput(150, 25, 2, "username", "");


    myForm.addElement(&usernameLabel);
    myForm.addElement(&usernameInput);
    myForm.print();

    // Симулираме интеракция
    usernameInput.interact();


    return 0;
}
