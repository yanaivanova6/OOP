#include <iostream>
#include <string>
#include <vector>

class BlockElement{
    protected:
        int width;
        int height;
        int borderWidth;
    public:
    BlockElement(int w = 0, int h = 0, int b = 0) : width(w), height(h), borderWidth(b){}
    virtual ~BlockElement() = default;
    virtual int area() const{
        return (width + 2 * borderWidth) * (height + 2 * borderWidth);
    }
};
class FormElement : virtual public BlockElement{
    protected:
        std::string name;
    public:
    FormElement(int w = 0, int h = 0, int b = 0,const std::string& n = "") : 
    BlockElement(w, h, b), name(n){}

    std::string getName() const{
        return name;
    }
};
class Label : public FormElement{
    private:
        std::string title;
    public:
    Label(int w = 0, int h = 0, int b = 0, const std::string& n = "", const std::string& t = "") :
    BlockElement(w, h, b), FormElement(w, h, b, n), title(t){}

    std::string getTitle() const{
        return title;
    }
};
class Interact : virtual public BlockElement{
    public:
    Interact(int w = 0, int h = 0, int b = 0) : BlockElement(w, h, b){}

    virtual void interact() = 0;
};
class Input : public FormElement, public Interact{
    private:
        std::string value;
    public:
    Input(int w = 0, int h = 0, int b = 0,const std::string& n = "", const std::string& v = ""):
    BlockElement(w, h, b), FormElement(w, h, b, n), Interact(w, h, b), value(v){}
    void interact() override {
        std::cout << "Enter name: " << name;
        std::getline(std::cin, value);
    }
    std::string getValue() const{
        return value;
    }
};
class Form{
    private:
        std::vector<FormElement*> elements;
    public:
    ~Form() = default;
    void addElements(FormElement* element){
        elements.push_back(element);
    }
    std::vector<std::string> data() const{
        std::vector<std::string> values;
        for(FormElement* el : elements){
            Input *ptr = dynamic_cast<Input*>(el);
            if(ptr != nullptr){
                values.push_back(ptr->getValue());
            }
        }
        return values;
    }
};
class SubmiButton : public FormElement, public Interact{
    private:
        Form &formref;
    public:
    SubmiButton(int w = 0, int h = 0, int b = 0, const std::string &n = "", Form& f = *(static_cast<Form*>(nullptr))) : 
    BlockElement(w, h, b), FormElement(w, h, b, n), Interact(w, h, b), formref(f){}

    void interact() override{
        std::vector<std::string> formData = formref.data();

        for (size_t i = 0; i < formData.size(); ++i) {
            std::cout << i + 1 << ": " << formData[i] << "\n";
        }
    }  
};
int main() {
    // 1. Създаваме формата
    Form myForm;

    Label nameLabel(150, 30, 1, "lbl_name", "Name:");
    Input nameInput(200, 30, 2, "username", "");

    Label emailLabel(150, 30, 1, "lbl_email", "Email:");
    Input emailInput(200, 30, 2, "email", "");

    SubmiButton submitBtn(100, 40, 3, "submit_btn", myForm);

    myForm.addElements(&nameLabel);
    myForm.addElements(&nameInput);
    myForm.addElements(&emailLabel);
    myForm.addElements(&emailInput);
    myForm.addElements(&submitBtn);

    std::cout << nameInput.area() << " px\n\n";

    nameInput.interact();
    emailInput.interact();

    submitBtn.interact();

    return 0;
}
