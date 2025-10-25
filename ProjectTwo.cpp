//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Matt Cillo
// Version     : 1.0
// Copyright   : Copyright © 2025 SNHU COCE
// Description : Project Two - Course Planner using BST
//============================================================================

#include <iostream>
#include <fstream>   // For file input
#include <vector>
#include <string>
#include <sstream>   // For splitting strings
#include <algorithm> // For sorting the vector used in PrintAllSorted and transform
#include <limits>    // For numeric_limits (input validation)

using namespace std;

// Forward declarations
struct Course; // Forward declare Course struct for displayCourse
void displayCourse(Course course);


// Course Structure Definition

// Structure to hold course data
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    // Default constructor
    Course() {}

    // Constructor for easy initialization
    Course(string num, string title) : courseNumber(num), courseTitle(title) {}
};

// Binary Search Tree Class Definition

class BinarySearchTree {

private:
    // Internal structure for tree nodes
    struct Node {
        Course course;
        Node* left;
        Node* right;

        // Default constructor
        Node() : left(nullptr), right(nullptr) {}

        // Initialize with a course
        Node(Course aCourse) : course(aCourse), left(nullptr), right(nullptr) {}
    };

    Node* root;

    // Private helper methods for recursion
    void addNode(Node* node, Course course);
    void inOrder(Node* node); // Helper for PrintAllSorted
    void destroyRecursive(Node* node);
    Course searchRecursive(Node* node, string courseNumber); // Helper for Search

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void Insert(Course course);
    Course Search(string courseNumber);
    void PrintAllSorted(); // Uses inOrder traversal
};

// Default constructor implementation
BinarySearchTree::BinarySearchTree() : root(nullptr) {}

// Destructor implementation
BinarySearchTree::~BinarySearchTree() {
    destroyRecursive(root);
}

// Private recursive helper to destroy the tree
void BinarySearchTree::destroyRecursive(Node* node) {
    if (node) {
        destroyRecursive(node->left);
        destroyRecursive(node->right);
        delete node;
        node = nullptr; // Good practice to nullify dangling pointers
    }
}

// Public Insert method - starts the insertion process
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        this->addNode(root, course);
    }
}

// Private recursive helper to add a node
void BinarySearchTree::addNode(Node* node, Course course) {
    // If the new course number is smaller, go left
    if (course.courseNumber.compare(node->course.courseNumber) < 0) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            this->addNode(node->left, course);
        }
    }
    // Otherwise, go right (handles equal keys by placing them right, though shouldn't happen with unique course numbers)
    else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            this->addNode(node->right, course);
        }
    }
}

// Public Search method - starts the search process
Course BinarySearchTree::Search(string courseNumber) {
    // Convert search key to uppercase to match data file format consistently
    transform(courseNumber.begin(), courseNumber.end(), courseNumber.begin(), ::toupper);
    return searchRecursive(this->root, courseNumber);
}

// Private recursive helper for searching
Course BinarySearchTree::searchRecursive(Node* node, string courseNumber) {
    // Base case: If node is null, course not found
    if (node == nullptr) {
        return Course(); // Return empty course
    }
    // Base case: If key is found
    if (node->course.courseNumber.compare(courseNumber) == 0) {
        return node->course;
    }

    // If key is smaller than node's key, recurse left
    if (courseNumber.compare(node->course.courseNumber) < 0) {
        return searchRecursive(node->left, courseNumber);
    }
    // Otherwise, recurse right
    else {
        return searchRecursive(node->right, courseNumber);
    }
}


// Public method to print all courses sorted - calls the inOrder helper
void BinarySearchTree::PrintAllSorted() {
    cout << "\nHere is a list of available courses:" << endl;
    this->inOrder(root);
}

// Private recursive helper for in-order traversal (prints sorted)
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
        inOrder(node->right);
    }
}

// Helper Functions


// Function to display course information including prerequisites
void displayCourse(Course course) {
    cout << course.courseNumber << ", " << course.courseTitle << endl;
    if (!course.prerequisites.empty()) {
        cout << "Prerequisites: ";
        for (size_t i = 0; i < course.prerequisites.size(); ++i) {
            // Print prerequisites separated by commas
            cout << course.prerequisites[i] << (i == course.prerequisites.size() - 1 ? "" : ", ");
        }
        cout << endl;
    }
    else {
        cout << "Prerequisites: None" << endl; // Explicitly state if none
    }
}

// Function to split a string by a delimiter (e.g., comma)
vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(str);
    while (getline(tokenStream, token, delimiter)) {
        // Ensure tokens don't have leading/trailing whitespace if any
        // token.erase(remove_if(token.begin(), token.end(), ::isspace), token.end());
        if (!token.empty()) { // Avoid adding empty tokens if there are consecutive delimiters
            tokens.push_back(token);
        }
    }
    return tokens;
}


// Function to load data from CSV file into the BST
// Returns true if loading was successful, false otherwise
bool loadCourses(const string& csvPath, BinarySearchTree& bst) {
    cout << "Loading data from " << csvPath << "..." << endl;
    ifstream file(csvPath);
    string line;
    int coursesLoaded = 0;

    if (!file.is_open()) {
        cerr << "Error: Could not open file " << csvPath << endl; // Use cerr for errors
        return false; // Indicate failure
    }

    // Temporary storage for validation
    vector<Course> tempCourseList; // Stores successfully parsed courses for validation pass
    vector<vector<string>> prerequisiteTokensList; // Stores prerequisite strings for each course

    // First Pass: Read file, parse, create objects, insert into BST
    while (getline(file, line)) {
        // Simple check to skip empty lines if any
        if (line.empty() || line.find_first_not_of(' ') == string::npos) {
            continue;
        }

        vector<string> tokens = split(line, ',');

        // Basic Validation 1: Check for minimum required fields (CourseNumber, Title)
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cerr << "Warning: Skipping invalid line (missing data): " << line << endl;
            continue;
        }

        // Convert course number to uppercase for consistency
        transform(tokens[0].begin(), tokens[0].end(), tokens[0].begin(), ::toupper);
        Course newCourse(tokens[0], tokens[1]);

        vector<string> currentPrereqTokens;
        for (size_t i = 2; i < tokens.size(); ++i) {
            // Convert prereq number to uppercase
            transform(tokens[i].begin(), tokens[i].end(), tokens[i].begin(), ::toupper);
            currentPrereqTokens.push_back(tokens[i]);
            // Temporarily add ALL prerequisites now, validation will happen later
            newCourse.prerequisites.push_back(tokens[i]);
        }

        bst.Insert(newCourse);
        tempCourseList.push_back(newCourse); // Store original parsed info for validation
        prerequisiteTokensList.push_back(currentPrereqTokens);
        coursesLoaded++;
    }
    file.close();

    cout << coursesLoaded << " courses read from file." << endl;

    // Second Pass: Validate prerequisites (check if they exist in the BST)
    cout << "Validating prerequisites..." << endl;
    bool allPrereqsValid = true;
    for (size_t i = 0; i < tempCourseList.size(); ++i) {
        const Course& courseToCheck = tempCourseList[i]; // Course from the first pass
        const vector<string>& prereqTokens = prerequisiteTokensList[i]; // Its prereqs

        for (const string& prereqNum : prereqTokens) {
            Course foundPrereq = bst.Search(prereqNum); // Search BST for the prerequisite course

            // Basic Validation 2: Check if prerequisite course number exists in the tree
            if (foundPrereq.courseNumber.empty()) {
                cerr << "Error: Invalid prerequisite '" << prereqNum
                    << "' listed for course '" << courseToCheck.courseNumber << "'. Prerequisite course not found." << endl;
                allPrereqsValid = false;
                // Note: We are only reporting errors. The Course object in the BST
                // still contains this invalid prerequisite in its list.
                // Removing it would require finding the node in the BST and modifying it.
            }
        }
    }
    if (allPrereqsValid) {
        cout << "All prerequisites appear valid (exist as courses)." << endl;
    }
    else {
        cout << "Warning: One or more prerequisites listed could not be found as courses in the data." << endl;
    }
    cout << "Data loading process complete." << endl;
    return true; // Indicate success
}



// Main Function (Program Entry Point)

int main() {
    BinarySearchTree courseTree; // Create the BST instance
    string csvFilePath = "ABCU_Advising_Program_Input.csv"; // Default file name
    bool dataLoaded = false; // Flag to track if data has been loaded

    cout << "Welcome to the course planner." << endl;

    int choice = 0;
    while (choice != 9) {
        // Display menu options
        cout << "\n------------------------------------" << endl;
        cout << "Menu:" << endl;
        cout << "  1. Load Course Data" << endl;
        cout << "  2. Print Course List (Sorted)" << endl;
        cout << "  3. Print Specific Course Info" << endl;
        cout << "  9. Exit Program" << endl;
        cout << "------------------------------------" << endl;
        cout << "\nPlease enter your choice: ";

        cin >> choice;

        // Input validation for non-numeric or out-of-range input
        if (cin.fail()) {
            cout << "\nError: Invalid input. Please enter a number from the menu." << endl;
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input line
            choice = 0; // Reset choice to ensure loop continues correctly
            continue;   // Restart loop to show menu again
        }

        string courseKey; // Variable to hold user input for course search

        switch (choice) {
        case 1:
            // Option 1: Load the file data
            // If data is already loaded, maybe ask user if they want to reload?
            // For now, clear the existing tree and load fresh.
            courseTree = BinarySearchTree(); // Create a new empty tree (old one is destructed)
            dataLoaded = loadCourses(csvFilePath, courseTree);
            break;

        case 2:
            // Option 2: Print an alphanumeric list
            if (!dataLoaded) {
                cout << "\nPlease load course data first (Option 1)." << endl;
            }
            else {
                courseTree.PrintAllSorted();
            }
            break;

        case 3:
            // Option 3: Print specific course info
            if (!dataLoaded) {
                cout << "\nPlease load course data first (Option 1)." << endl;
            }
            else {
                cout << "\nWhat course do you want to know about? (e.g., CSCI100): ";
                cin >> courseKey;

                Course foundCourse = courseTree.Search(courseKey);

                cout << endl; // Add a newline for better formatting
                if (!foundCourse.courseNumber.empty()) {
                    displayCourse(foundCourse);
                }
                else {
                    // Convert input key to uppercase for consistent "not found" message
                    transform(courseKey.begin(), courseKey.end(), courseKey.begin(), ::toupper);
                    cout << "Course " << courseKey << " not found." << endl;
                }
            }
            break;

        case 9:
            // Option 9: Exit
            cout << "\nThank you for using the course planner!" << endl;
            break;

        default:
            // Handle invalid menu options
            cout << "\nError: " << choice << " is not a valid option. Please try again." << endl;
            break;
        }
    }

    return 0; // Successful execution
}