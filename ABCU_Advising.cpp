/* ==============
// SNHU CS300
// 12/20/26
// Dade Perron
// ==============*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <utility>
using namespace std;

struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

struct Node {
    Course course;
    Node* left = nullptr;
    Node* right = nullptr;
    explicit Node(const Course& value) : course(value) {}
};

class BinarySearchTree {
private:
    Node* root = nullptr;

    // Visit left subtree, current node, then right subtree.
    void inOrder(const Node* node) const {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->course.courseNumber << ", "
             << node->course.courseTitle << '\n';
        inOrder(node->right);
    }

    // Release all dynamically allocated nodes.
    void deleteTree(Node* node) {
        if (node == nullptr) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    BinarySearchTree() = default;
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;
    ~BinarySearchTree() { deleteTree(root); }

    // Insert by course number; reject duplicate keys.
    bool Insert(const Course& course) {
        Node** current = &root;
        while (*current != nullptr) {
            if (course.courseNumber < (*current)->course.courseNumber)
                current = &(*current)->left;
            else if (course.courseNumber > (*current)->course.courseNumber)
                current = &(*current)->right;
            else return false;
        }
        *current = new Node(course);
        return true;
    }

    const Course* Search(const string& number) const {
        const Node* current = root;
        while (current != nullptr) {
            if (number == current->course.courseNumber)
                return &current->course;
            if (number < current->course.courseNumber)
                current = current->left;
            else current = current->right;
        }
        return nullptr;
    }

    void PrintCourseList() const { inOrder(root); }

    // Exchange roots only after the new file passes validation.
    void Swap(BinarySearchTree& other) { swap(root, other.root); }
};

string trim(const string& value) {
    size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

string toUpperCase(string value) {
    for (char& ch : value)
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return value;
}

bool loadCourses(const string& fileName, BinarySearchTree& bst) {
    ifstream file(fileName);
    //File load Validation
    if (!file) {
        cout << "Error: Unable to open file.\n";
        return false;
    }

    BinarySearchTree newTree;
    vector<string> courseNumbers;
    string line;
    size_t lineNumber = 0;

    // First pass: parse each record and insert into the BST.
    while (getline(file, line)) {
        ++lineNumber;
        if (trim(line).empty()) continue;
        stringstream ss(line);
        Course course;
        string prerequisite;
        getline(ss, course.courseNumber, ',');
        getline(ss, course.courseTitle, ',');
        course.courseNumber = toUpperCase(trim(course.courseNumber));
        course.courseTitle = trim(course.courseTitle);
        if (course.courseNumber.empty() || course.courseTitle.empty()) {
            cout << "Error: Invalid course format on line " << lineNumber << '\n';
            return false;
        }
        while (getline(ss, prerequisite, ',')) {
            prerequisite = toUpperCase(trim(prerequisite));
            if (!prerequisite.empty()) course.prerequisites.push_back(prerequisite);
        }
        if (!newTree.Insert(course)) {
            cout << "Error: Duplicate course " << course.courseNumber << '\n';
            return false;
        }
        courseNumbers.push_back(course.courseNumber);
    }
    if (file.bad() || courseNumbers.empty()) {
        cout << "Error: File read failed or no courses found.\n";
        return false;
    }

    // Second pass: validate prerequisites using BST searches.
    for (const string& number : courseNumbers) {
        const Course* course = newTree.Search(number);
        for (const string& prerequisite : course->prerequisites) {
            if (newTree.Search(prerequisite) == nullptr) {
                cout << "Error: Missing prerequisite " << prerequisite
                     << " for " << number << '\n';
                return false;
            }
        }
    }
    file.close();
    bst.Swap(newTree);
    cout << courseNumbers.size() << " courses loaded successfully.\n";
    return true;
}

void printCourseInformation(const BinarySearchTree& bst, string number) {
    const Course* course = bst.Search(toUpperCase(trim(number)));
    if (course == nullptr) {
        cout << "Error: Course not found.\n";
        return;
    }
    cout << course->courseNumber << ", " << course->courseTitle << '\n';
    cout << "Prerequisites:\n";
    if (course->prerequisites.empty()) cout << "None\n";
    for (const string& number : course->prerequisites) {
        const Course* prerequisite = bst.Search(number);
        if (prerequisite != nullptr)
            cout << prerequisite->courseNumber << ", " << prerequisite->courseTitle << '\n';
    }
}

int main() {
    BinarySearchTree bst;
    bool dataLoaded = false;
    string choice, fileName, courseNumber;
    cout << "Welcome to the course planner.\n";
    do {
        cout << "\n1. Load Data Structure.\n2. Print Course List.\n"
             << "3. Print Course Information.\n9. Exit.\n"
             << "What would you like to do? ";
        if (!getline(cin, choice)) break;
        choice = trim(choice);
        if (choice.size() != 1) {
            cout << "Invalid menu option.\n";
            continue;
        }
        switch (choice[0]) {
        case '1':
            cout << "Enter the course data file name: ";
            if (!getline(cin, fileName)) return 0;
            if (loadCourses(fileName, bst)) dataLoaded = true;
            break;
        case '2':
            if (!dataLoaded) cout << "Error: Load course data first.\n";
            else {
                cout << "Here is a sample schedule:\n";
                bst.PrintCourseList();
            }
            break;
        case '3':
            if (!dataLoaded) cout << "Error: Load course data first.\n";
            else {
                cout << "What course do you want to know about? ";
                if (!getline(cin, courseNumber)) return 0;
                printCourseInformation(bst, courseNumber);
            }
            break;
        case '9':
            cout << "Thank you for using the course planner!\n";
            break;
        default:
            cout << "Invalid menu option.\n";
        }
    } while (choice != "9");
    return 0;
}
