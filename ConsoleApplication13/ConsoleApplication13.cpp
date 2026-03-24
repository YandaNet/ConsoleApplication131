#include <iostream>
#include <string>
using namespace std;

class IMessage {
public:
    virtual ~IMessage() = default;
    virtual string getMessage() = 0;
};

class SMessage : public IMessage {
private:
    string text;
public:
    SMessage(string _text) {
		text = _text;
    }

    string getMessage() override {
        return text;
    }
};


class MessageDecorator : public IMessage {
protected:
    IMessage* obj;
public:
    MessageDecorator(IMessage* msg)  {
		obj = msg;
    }

    virtual ~MessageDecorator() {
        delete obj;
    }
};


class ImportantMessage : public MessageDecorator {
public:
    ImportantMessage(IMessage* obj) : MessageDecorator(obj) {}

    string getMessage() override {
        return "{Important} " + obj->getMessage();
    }
};


class SignedMessage : public MessageDecorator {
public:
    SignedMessage(IMessage* obj) : MessageDecorator(obj) {}

    string getMessage() override {
        return obj->getMessage() + " --Admin";
    }
};

int main() {

    IMessage* msg = new SignedMessage(new ImportantMessage(new SMessage("Server is down")));

    cout << msg->getMessage() << endl;

    delete msg;
}