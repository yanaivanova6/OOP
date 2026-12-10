#include <iostream>
#include <string>
#include <functional>

class TextTransformator{
    protected:
        std::string accumulated_text;
    public:
        TextTransformator() : accumulated_text(""){}
        virtual void append(const std::string &word) = 0;
        virtual std::string getResults() const = 0;
        virtual ~TextTransformator() = default;
};
class UpperTransformer : public TextTransformator{
    public:
        void append(const std::string &word) override
        {
            std::string upper_word = " ";
            for (char c : word)
            {
                if (c >= 'a' && c <= 'z'){
                    upper_word += (c - 32);
                }else{
                    upper_word += c;
                }
            }
            accumulated_text += upper_word;
        }
       
};
class FilterTransformer : public TextTransformator{
    private:
        char filter_char;
    public:
    FilterTransformer(char f) : filter_char(f){}
    void append(const std::string& word) override {
        if(!word.empty() && word[0] == filter_char){
            return;
        }
        accumulated_text += word;
    }
    
};
class MapTransformer : public TextTransformator{
    std::function<std::string(std::string)> transform_func;
    std::string prefix;

public:
    MapTransformer(std::function<std::string(std::string)> f,const std::string& p) :
    transform_func(f), prefix(p) {}
    void append(const std::string& word) override {
        accumulated_text += transform_func(word);
    }
    std::string getResults() const override {
        return prefix + accumulated_text;
    }

};
std::string processText(const std::vector<std::string>& words, TextTransformator* transformer) {
    if (transformer == nullptr) return "";

    for (const std::string& word : words) {
        transformer->append(word);
    }
    return transformer->getResults();
}
int main(){
    std::vector<std::string> words = {"hello", "fmi"};
    MapTransformer *t = new MapTransformer([](std::string s){ return s + " "; }, "START");
    std::cout << processText(words, t) << std::endl;
    return 0;
}