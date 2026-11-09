
#include <iostream>
#include <fstream>
#include <string>
#include <stack>

using namespace std;

struct Node {
    string text;   // either an animal or a question
    Node* yes;     // where to go if they say yes
    Node* no;      // where to go if they say no
};
\
// makes a new animal at the bottom of the tree
Node* makeAnimal(string name) {
    Node* node = new Node;
    node->text = name;
    node->yes = nullptr;
    node->no = nullptr;
    return node;
}

// makes a question with a yes side and a no side
Node* makeProperty(string property, Node* yesChild, Node* noChild) {
    Node* node = new Node;
    node->text = property;
    node->yes = yesChild;
    node->no = noChild;
    return node;
}

// if nothing is under it then it has to be an animal
bool isAnimal(Node* node) {
    return node->yes == nullptr && node->no == nullptr;
}

// shows the question and grabs whatever the user types back
string ask(string question) {
    cout << "zoo: " << question << endl;
    cout << "user: ";
    string answer;
    if (!getline(cin, answer)) {
        answer = "no";   
    }
    return answer;
}

// keeps asking until we get a yes or a no
// yes gives back true and no gives back false
bool askYesNo(string question) {
    while (true) {
        string answer = ask(question);
        if (answer == "yes") {
            return true;
        }
        if (answer == "no") {
            return false;
        }
        cout << "zoo: please type yes or no." << endl;
    }
}

// one full round of the game
void playRound(Node* root) {
    ask("think of an animal.");

    // start at the top and keep going down till we hit an animal
    Node* current = root;
    while (!isAnimal(current)) {
        if (askYesNo("does it have this property: " + current->text + "?")) {
            current = current->yes;
        } else {
            current = current->no;
        }
    }

    // we made it to an animal so take a guess
    if (askYesNo("is it a " + current->text + "?")) {
        cout << "zoo: yea!" << endl;
        return;
    }

    // guessed wrong so learn the new animal
    string oldAnimal = current->text;
    string newAnimal = ask("I give up.  What is it?");
    string property = ask("name a property that a " + newAnimal + " has that a " + oldAnimal + " does not.");
    current->text = property;
    current->yes = makeAnimal(newAnimal);
    current->no = makeAnimal(oldAnimal);
}

// saves the tree in post order so both sides go first and then the question
void saveNode(Node* node, ofstream& file) {
    if (isAnimal(node)) {
        file << "a " << node->text << endl;
    } else {
        saveNode(node->yes, file);
        saveNode(node->no, file);
        file << "p " << node->text << endl;
    }
}

void saveTree(Node* root) {
    ofstream file("zoo.txt");
    saveNode(root, file);
    file.close();
}

// loads the tree back in from the file
Node* loadTree() {
    ifstream file("zoo.txt");
    if (!file) {
        return nullptr;
    }

    stack<Node*> nodes;
    string line;

    while (getline(file, line)) {
        if (line.length() < 3) {
            continue;   // skip empty lines
        }

        char kind = line[0];           // a means animal and p means question
        string text = line.substr(2);  // the rest of the line after the letter and the space

        if (kind == 'a') {
            nodes.push(makeAnimal(text));
        } else if (kind == 'p') {
            if (nodes.size() < 2) {
                return nullptr;   // the file is messed up
            }
            // the no side was saved last so it comes off the stack first
            Node* noChild = nodes.top();
            nodes.pop();
            Node* yesChild = nodes.top();
            nodes.pop();
            nodes.push(makeProperty(text, yesChild, noChild));
        }
    }

    if (nodes.size() != 1) {
        return nullptr;   // the file is messed up
    }
    return nodes.top();
}

// cleans up all the nodes when we are done
void deleteTree(Node* node) {
    if (node == nullptr) {
        return;
    }
    deleteTree(node->yes);
    deleteTree(node->no);
    delete node;
}

int main() {
    Node* root = loadTree();

    // no saved zoo yet so start with just a horse
    if (root == nullptr) {
        root = makeAnimal("horse");
    }

    bool playAgain = true;
    while (playAgain) {
        playRound(root);
        playAgain = askYesNo("want to play again?");
    }

    saveTree(root);
    cout << "zoo: saved to zoo.txt. bye!" << endl;

    deleteTree(root);
    return 0;
}
