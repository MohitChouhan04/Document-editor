#include <iostream>
#include<vector>
#include<fstream>
#include<string>


using namespace std;

class Documentelement{
    public:
    virtual string render() = 0;

};

class Textelement : public Documentelement{
    private:
    string text;
    public:
    Textelement(string text){
        this->text = text;
    }
    string render() override{
        return text;
    }
};
class ImageElement : public Documentelement{
    private:
    string imagepath;
    public:
    ImageElement(string imagepath){
        this->imagepath = imagepath;

    }
    string render() override{
        return "Image:"+imagepath;
    }

};
class newlineelement : public Documentelement{
    public:
    string render() override{
        return "\n";
    }
};
class tabspaceelement : public Documentelement{
    public:
    string render() override{
        return "\t";
    }

};

class Document{
    private:
    vector<Documentelement*>  Documentelements;
    public:
    void addelement(Documentelement* element){
        Documentelements.push_back(element);
    }
    string render() {
        string result;
        for(auto element : Documentelements){
            result += element->render();
        }
        return result;
    }

};

class persistance {
    public:
    virtual void save(string data) = 0;

};
class filestorage : public persistance{
    public:
    void save(string data) override{
        ofstream outFile("document.txt");
        if(outFile){
            outFile << data;
            outFile.close();
            cout<<"document saved to document.txt" <<endl;
        }
        else{
            cout<<"error: unable to open file for a writing."<<endl;
        }
    }
};

class dbstorage : public persistance{
    public:
    void save(string data) override{
        
    }

};
class documenteditor{
    private:
    Document* document;
    persistance* storage;
    string renderedDocument;
    public:
    documenteditor(Document* document, persistance* storage){
        this->document = document;
        this->storage=storage;

    }
    void addtext(string text){
        document->addelement(new Textelement(text));
    }

    void addImage(string imagepath){
        document->addelement(new ImageElement(imagepath));
    }
    void addnewline(){
        document->addelement(new newlineelement());
    }
    void addtabspace(){
        document->addelement(new tabspaceelement());
    }
    string renderDocument(){
        if(renderedDocument.empty()){
            renderedDocument = document->render();
        }
        return renderedDocument;
    }
    void saveDocument(){
        storage->save(renderDocument());
    }

};
int main(){
    Document* document = new Document();
    persistance* persistance = new filestorage();

    documenteditor* editor = new documenteditor(document,persistance);
    editor->addtext("hello world");
    editor->addnewline();
    editor->addtext("this is a real world document editor example");
    editor->addnewline();
    editor->addtabspace();
    editor->addtext("indented text after a tab space ");
    editor->addnewline();
    editor->addImage("picture.jpg");
    cout<<editor->renderDocument() << endl;
    editor->saveDocument();
    return 0;

}