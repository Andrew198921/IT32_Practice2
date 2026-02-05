#include <iostream>
#include <stdio.h>
#include <string.h>

using namespace std;

#define wellcome_message "Wellcome! You can use this program as follow:\n" \
                "   type \"show\" to show current message\n" \
                "   type \"undo\" to undo\n" \
                "   start new message with # to add to current message (max 1024 chars)\n";

#define wrong_input_message "Wrong input!\n";

#define LINE_SIZE 1024

constexpr int grill_symbol = 35;

enum class MessageType {
    UNDO,
    SHOW,
    NEW_MESSAGE,
    INVALID
};

class InputValidator {
public:
    MessageType checkMessageType(const char* line) {
        if (strncmp(line, "undo", 4) == 0) {
            return MessageType::UNDO;
        }
        if (strncmp(line, "show", 4) == 0) {
            return MessageType::SHOW;
        }
        if (line[0] == grill_symbol) {
            return MessageType::NEW_MESSAGE;
        }
        return MessageType::INVALID;
    }
};


class Message {
public:
    int length;
    char* arr;

    Message() {
        arr = NULL;
        length = 0;
    }

    Message(const char* str) {
        length = strlen(str);
        arr = new char[length + 1];
        strcpy_s(arr,length + 1 ,str);
    }

    Message(const Message& other) {
        length = other.length;
        arr = new char[length + 1];
        strcpy_s(arr,length + 1,other.arr);
    }

    Message& operator=(const Message& other) {
        if (this != &other) {
            delete[] arr;
            length = other.length;
            arr = new char[length + 1];
            strcpy_s(arr,length + 1,other.arr);
        }
        return *this;
    }

    const char* getLine() {
        return arr;
    }

    ~Message() {
        delete[] arr;
    }
};

class MessageArray {
private:
    void copySelf(Message* newMessages) {
        for (int i = 0; i < size; i++) {
            newMessages[i] = messages[i];
        }
    }

public:
    Message* messages;
    int size;

    MessageArray() {
        messages = NULL;
        size = 0;
    }

    void undoLastMessage() {
        if (size == 0) return;
        size--;
    }

    void addMessage(Message message) {
        Message* newMessages = new Message[size + 1];
        copySelf(newMessages);
        newMessages[size] = message;
        delete[] messages;
        messages = newMessages;
        size++;
    }

    ~MessageArray() {
        delete[] messages;
    }
};

class MessagesPrinter {
public:
    void printMessages(MessageArray& messageArray) {
        for (int i = 0; i < messageArray.size; i++) {
            cout << messageArray.messages[i].arr;
        }
        cout << endl;
    }
};

int main() {
    cout << wellcome_message;
    cout << "Type one of the command below\n\n";
    char line[LINE_SIZE + 1];
    InputValidator validator = {};
    MessageArray messages = {};
    MessagesPrinter printer = {};

    while (true) {
        if (fgets(line, LINE_SIZE, stdin) == NULL) {
            cerr << "Failed to read input\n";
            return -1;
        };

        line[strcspn(line, "\n")] = '\0';

        MessageType messageType = validator.checkMessageType(line);
        
        if (messageType == MessageType::INVALID) {
            cerr << wrong_input_message;
            cerr << endl;
            continue;
        }

        if (messageType == MessageType::NEW_MESSAGE) {
            Message newMessage{ line + 1 };
            messages.addMessage(newMessage);
        }

        if (messageType == MessageType::SHOW) {
            printer.printMessages(messages);
        }

        if (messageType == MessageType::UNDO) {
            messages.undoLastMessage();
        }
    }

    return 0;
}
