//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Isaiah Bryant
// Version     : 1.0
// Description : Project Two
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

//============================================================================
// Global definitions visible to all methods and classes
//============================================================================

// holds the information for one course
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// tree node that holds a course and pointers to its children
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node() {
        left = nullptr;
        right = nullptr;
    }

    Node(Course aCourse) : Node() {
        course = aCourse;
    }
};

//============================================================================
// Binary Search Tree class definition
//============================================================================

class BinarySearchTree {
private:
    Node* root;

    void inOrder(Node* node);
    void destroyTree(Node* node);
    string toUpper(string str);
    string trim(string str);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void Clear();
    void Insert(Course course);
    bool LoadCourses(string filename);
    Course Search(string courseNumber);
    void PrintCourseList();
    void PrintCourse(string courseNumber);
};

// start with an empty tree
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

// free all nodes when the tree is destroyed
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

// delete every node using a post-order walk
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// empty the tree so the file can be loaded again without duplicates
void BinarySearchTree::Clear() {
    destroyTree(root);
    root = nullptr;
}

// convert a string to uppercase so input is not case sensitive
string BinarySearchTree::toUpper(string str) {
    for (unsigned int i = 0; i < str.size(); i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
    return str;
}

// remove spaces, tabs, and carriage returns from both ends of a string
string BinarySearchTree::trim(string str) {
    size_t start = str.find_first_not_of(" \t\r");
    if (start == string::npos) {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\r");
    return str.substr(start, end - start + 1);
}

// add a course to the tree in order by course number
void BinarySearchTree::Insert(Course course) {
    // empty tree, new course becomes the root
    if (root == nullptr) {
        root = new Node(course);
        return;
    }

    // walk down the tree until an open spot is found
    Node* node = root;
    while (node != nullptr) {
        // smaller course numbers go left
        if (course.courseNumber < node->course.courseNumber) {
            if (node->left == nullptr) {
                node->left = new Node(course);
                return;
            }
            node = node->left;
        }
        // larger or equal course numbers go right
        else {
            if (node->right == nullptr) {
                node->right = new Node(course);
                return;
            }
            node = node->right;
        }
    }
}

// read the file, check the format and prerequisites, then load the tree
// returns true if the courses were loaded
bool BinarySearchTree::LoadCourses(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open file " << filename << endl;
        return false;
    }

    vector<vector<string>> parsedLines;
    vector<string> allCourseNumbers;
    string line;
    int lineNumber = 0;

    // first pass: read every line and check the format
    while (getline(file, line)) {
        lineNumber++;

        // remove a byte order mark if the file was saved with one
        if (lineNumber == 1 && line.size() >= 3 && line.substr(0, 3) == "\xEF\xBB\xBF") {
            line = line.substr(3);
        }

        if (trim(line).empty()) continue;

        // split the line on commas
        vector<string> tokens;
        stringstream ss(line);
        string token;
        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        // every line needs at least a course number and a title
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Error: line " << lineNumber << " is missing a course number or title" << endl;
            file.close();
            return false;
        }

        tokens[0] = toUpper(tokens[0]);
        allCourseNumbers.push_back(tokens[0]);
        parsedLines.push_back(tokens);
    }
    file.close();

    // second pass: make sure every prerequisite is a course in the file
    for (unsigned int i = 0; i < parsedLines.size(); i++) {
        for (unsigned int j = 2; j < parsedLines[i].size(); j++) {
            string prereq = toUpper(parsedLines[i][j]);
            if (prereq.empty()) continue;   // skip blank trailing fields

            if (prereq == parsedLines[i][0]) {
                cout << "Error: " << prereq << " lists itself as a prerequisite" << endl;
                return false;
            }
            if (find(allCourseNumbers.begin(), allCourseNumbers.end(), prereq) == allCourseNumbers.end()) {
                cout << "Error: prerequisite " << prereq << " for " << parsedLines[i][0]
                    << " is not in the file" << endl;
                return false;
            }
        }
    }

    // file is valid, clear any old data and build the courses
    Clear();
    for (unsigned int i = 0; i < parsedLines.size(); i++) {
        Course course;
        course.courseNumber = parsedLines[i][0];
        course.courseName = parsedLines[i][1];

        for (unsigned int j = 2; j < parsedLines[i].size(); j++) {
            if (!parsedLines[i][j].empty()) {
                course.prerequisites.push_back(toUpper(parsedLines[i][j]));
            }
        }

        Insert(course);
    }

    cout << parsedLines.size() << " courses loaded" << endl;
    return true;
}

// find a course by number, returns an empty course if not found
Course BinarySearchTree::Search(string courseNumber) {
    courseNumber = toUpper(trim(courseNumber));
    Node* current = root;

    // go left or right based on the comparison until found
    while (current != nullptr) {
        if (current->course.courseNumber == courseNumber) {
            return current->course;
        }
        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    Course empty;
    return empty;
}

// in-order traversal prints the courses in alphanumeric order
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseName << endl;
        inOrder(node->right);
    }
}

void BinarySearchTree::PrintCourseList() {
    inOrder(root);
}

// print a course title and the number and title of each prerequisite
void BinarySearchTree::PrintCourse(string courseNumber) {
    Course course = Search(courseNumber);

    if (course.courseNumber.empty()) {
        cout << "Course " << toUpper(trim(courseNumber)) << " not found" << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.courseName << endl;

    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites:" << endl;
    for (unsigned int i = 0; i < course.prerequisites.size(); i++) {
        // look up each prerequisite so its title can be printed too
        Course prereq = Search(course.prerequisites[i]);
        cout << "  " << prereq.courseNumber << ", " << prereq.courseName << endl;
    }
}

//============================================================================
// main()
//============================================================================

int main() {
    BinarySearchTree* courses = new BinarySearchTree();
    int choice = 0;
    bool dataLoaded = false;
    string filename;
    string courseNumber;

    cout << "Welcome to the course planner." << endl << endl;

    while (choice != 9) {
        cout << "  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";
        cin >> choice;

        // clear bad input like letters so the loop doesn't break
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter 1, 2, 3, or 9." << endl << endl;
            choice = 0;
            continue;
        }

        switch (choice) {
        case 1:
            cout << "Enter the file name: ";
            // getline so file names with spaces work
            getline(cin >> ws, filename);
            if (courses->LoadCourses(filename)) {
                dataLoaded = true;
            }
            break;

        case 2:
            // data has to be loaded before the list can print
            if (!dataLoaded) {
                cout << "Please load the data first (option 1)." << endl;
                break;
            }
            cout << "Here is a sample schedule:" << endl << endl;
            courses->PrintCourseList();
            break;

        case 3:
            // data has to be loaded before searching
            if (!dataLoaded) {
                cout << "Please load the data first (option 1)." << endl;
                break;
            }
            cout << "What course do you want to know about? ";
            getline(cin >> ws, courseNumber);
            courses->PrintCourse(courseNumber);
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
        cout << endl;
    }

    delete courses;
    return 0;
}
