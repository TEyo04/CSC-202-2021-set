#include <algorithm>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

class Book {
public:
    Book() = default;
    Book(int id, const std::string &title, const std::string &author)
        : id_(id), title_(title), author_(author), available_(true) {}

    int getId() const { return id_; }
    const std::string &getTitle() const { return title_; }
    const std::string &getAuthor() const { return author_; }

    bool isAvailable() const { return available_; }
    void setAvailability(bool status) { available_ = status; }

private:
    int id_{};
    std::string title_;
    std::string author_;
    bool available_{true};
};

class Borrower {
public:
    Borrower() = default;
    Borrower(int id, const std::string &name)
        : id_(id), name_(name), capacity_(5), currentSize_(0) {
        loanHistory_ = new int[capacity_];
    }

    Borrower(const Borrower &other)
        : id_(other.id_), name_(other.name_), capacity_(other.capacity_), currentSize_(other.currentSize_) {
        loanHistory_ = new int[capacity_];
        for (int i = 0; i < currentSize_; ++i) {
            loanHistory_[i] = other.loanHistory_[i];
        }
    }

    Borrower &operator=(const Borrower &other) {
        if (this != &other) {
            delete[] loanHistory_;
            id_ = other.id_;
            name_ = other.name_;
            capacity_ = other.capacity_;
            currentSize_ = other.currentSize_;
            loanHistory_ = new int[capacity_];
            for (int i = 0; i < currentSize_; ++i) {
                loanHistory_[i] = other.loanHistory_[i];
            }
        }
        return *this;
    }

    ~Borrower() {
        delete[] loanHistory_;
    }

    int getId() const { return id_; }
    const std::string &getName() const { return name_; }

    bool addLoan(int bookId) {
        if (currentSize_ >= 5) {
            return false;
        }
        loanHistory_[currentSize_] = bookId;
        ++currentSize_;
        return true;
    }

    bool removeLoan(int bookId) {
        for (int i = 0; i < currentSize_; ++i) {
            if (loanHistory_[i] == bookId) {
                for (int j = i; j < currentSize_ - 1; ++j) {
                    loanHistory_[j] = loanHistory_[j + 1];
                }
                --currentSize_;
                return true;
            }
        }
        return false;
    }

    bool checkOverdue() const {
        return currentSize_ > 5;
    }

    void printLoans() const {
        if (currentSize_ == 0) {
            std::cout << "None";
            return;
        }
        for (int i = 0; i < currentSize_; ++i) {
            std::cout << loanHistory_[i];
            if (i < currentSize_ - 1) {
                std::cout << ", ";
            }
        }
    }

private:
    int id_{};
    std::string name_;
    int *loanHistory_{nullptr};
    int capacity_{5};
    int currentSize_{0};
};

template <typename T>
class AVLTree {
public:
    ~AVLTree() {
        clear(root_);
    }

    bool insert(const T &value) {
        bool inserted = false;
        root_ = insert(root_, value, inserted);
        return inserted;
    }

    T *find(int id) {
        AVLNode *node = root_;
        while (node) {
            if (id < node->data.getId()) {
                node = node->left;
            } else if (id > node->data.getId()) {
                node = node->right;
            } else {
                return &node->data;
            }
        }
        return nullptr;
    }

    void inorder() const {
        inorder(root_);
    }

private:
    struct AVLNode {
        T data;
        AVLNode *left{nullptr};
        AVLNode *right{nullptr};
        int height{1};
    };

    AVLNode *root_{nullptr};

    void clear(AVLNode *node) {
        if (!node) {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }

    int height(AVLNode *node) const {
        return node ? node->height : 0;
    }

    int balanceFactor(AVLNode *node) const {
        return node ? height(node->left) - height(node->right) : 0;
    }

    AVLNode *rightRotate(AVLNode *y) {
        AVLNode *x = y->left;
        AVLNode *t2 = x->right;

        x->right = y;
        y->left = t2;

        y->height = std::max(height(y->left), height(y->right)) + 1;
        x->height = std::max(height(x->left), height(x->right)) + 1;

        return x;
    }

    AVLNode *leftRotate(AVLNode *x) {
        AVLNode *y = x->right;
        AVLNode *t2 = y->left;

        y->left = x;
        x->right = t2;

        x->height = std::max(height(x->left), height(x->right)) + 1;
        y->height = std::max(height(y->left), height(y->right)) + 1;

        return y;
    }

    AVLNode *insert(AVLNode *node, const T &value, bool &inserted) {
        if (!node) {
            inserted = true;
            return new AVLNode{value};
        }

        if (value.getId() < node->data.getId()) {
            node->left = insert(node->left, value, inserted);
        } else if (value.getId() > node->data.getId()) {
            node->right = insert(node->right, value, inserted);
        } else {
            inserted = false;
            return node;
        }

        node->height = 1 + std::max(height(node->left), height(node->right));
        int balance = balanceFactor(node);

        if (balance > 1 && value.getId() < node->left->data.getId()) {
            return rightRotate(node);
        }
        if (balance < -1 && value.getId() > node->right->data.getId()) {
            return leftRotate(node);
        }
        if (balance > 1 && value.getId() > node->left->data.getId()) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && value.getId() < node->right->data.getId()) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void inorder(AVLNode *node) const {
        if (!node) {
            return;
        }
        inorder(node->left);
        std::cout << node->data.getId() << " - ";
        if constexpr (std::is_same<T, Book>::value) {
            std::cout << node->data.getTitle() << " by " << node->data.getAuthor();
            std::cout << " | " << (node->data.isAvailable() ? "Available" : "Checked out");
        } else {
            std::cout << node->data.getName();
            std::cout << " | Loans: ";
            node->data.printLoans();
            std::cout << "\n";
            return;
        }
        std::cout << "\n";
        inorder(node->right);
    }
};

struct Transaction {
    enum class Type { Issue, Return } type;
    int bookId;
    int borrowerId;
};

class TransactionQueue {
public:
    void enqueue(const Transaction &transaction) {
        Node *node = new Node{transaction, nullptr};
        if (!rear_) {
            front_ = rear_ = node;
            return;
        }
        rear_->next = node;
        rear_ = node;
    }

    bool dequeue(Transaction &transaction) {
        if (!front_) {
            return false;
        }
        Node *temp = front_;
        transaction = temp->data;
        front_ = front_->next;
        if (!front_) {
            rear_ = nullptr;
        }
        delete temp;
        return true;
    }

    bool empty() const {
        return front_ == nullptr;
    }

private:
    struct Node {
        Transaction data;
        Node *next;
    };

    Node *front_{nullptr};
    Node *rear_{nullptr};
};

struct OverdueItem {
    int daysOverdue;
    int bookId;
};

class OverdueMaxHeap {
public:
    void push(int daysOverdue, int bookId) {
        heap_.push_back({daysOverdue, bookId});
        heapifyUp(static_cast<int>(heap_.size()) - 1);
    }

    bool pop(OverdueItem &item) {
        if (heap_.empty()) {
            return false;
        }
        item = heap_.front();
        heap_[0] = heap_.back();
        heap_.pop_back();
        heapifyDown(0);
        return true;
    }

    bool empty() const {
        return heap_.empty();
    }

private:
    std::vector<OverdueItem> heap_;

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap_[index].daysOverdue <= heap_[parent].daysOverdue) {
                break;
            }
            std::swap(heap_[index], heap_[parent]);
            index = parent;
        }
    }

    void heapifyDown(int index) {
        int size = static_cast<int>(heap_.size());
        while (true) {
            int left = index * 2 + 1;
            int right = index * 2 + 2;
            int largest = index;

            if (left < size && heap_[left].daysOverdue > heap_[largest].daysOverdue) {
                largest = left;
            }
            if (right < size && heap_[right].daysOverdue > heap_[largest].daysOverdue) {
                largest = right;
            }
            if (largest == index) {
                break;
            }
            std::swap(heap_[index], heap_[largest]);
            index = largest;
        }
    }
};

class LibraryManager {
public:
    bool addBook(int id, const std::string &title, const std::string &author) {
        return bookTree_.insert(Book{id, title, author});
    }

    bool addBorrower(int id, const std::string &name) {
        return borrowerTree_.insert(Borrower{id, name});
    }

    void requestIssueBook(int borrowerId, int bookId) {
        transactions_.enqueue(Transaction{Transaction::Type::Issue, bookId, borrowerId});
        processNextTransaction();
    }

    void requestReturnBook(int borrowerId, int bookId) {
        transactions_.enqueue(Transaction{Transaction::Type::Return, bookId, borrowerId});
        processNextTransaction();
    }

    void printInventory() const {
        bookTree_.inorder();
    }

    void printBorrowers() const {
        borrowerTree_.inorder();
    }

    void registerOverdue(int bookId, int daysOverdue) {
        overdueHeap_.push(daysOverdue, bookId);
    }

    bool processMostOverdue(OverdueItem &item) {
        return overdueHeap_.pop(item);
    }

private:
    AVLTree<Book> bookTree_;
    AVLTree<Borrower> borrowerTree_;
    TransactionQueue transactions_;
    OverdueMaxHeap overdueHeap_;

    void processNextTransaction() {
        if (transactions_.empty()) {
            return;
        }
        Transaction transaction{};
        if (!transactions_.dequeue(transaction)) {
            return;
        }

        Book *book = bookTree_.find(transaction.bookId);
        Borrower *borrower = borrowerTree_.find(transaction.borrowerId);

        if (!book || !borrower) {
            std::cout << "Transaction failed: book or borrower not found.\n";
            return;
        }

        if (transaction.type == Transaction::Type::Issue) {
            if (!book->isAvailable()) {
                std::cout << "Book is not available.\n";
                return;
            }
            if (!borrower->addLoan(book->getId())) {
                std::cout << "Borrower has reached the loan limit.\n";
                return;
            }
            book->setAvailability(false);
            std::cout << "Book issued successfully.\n";
        } else {
            if (borrower->removeLoan(book->getId())) {
                book->setAvailability(true);
                std::cout << "Book returned successfully.\n";
            } else {
                std::cout << "Borrower does not have this book.\n";
            }
        }
    }
};

void displayMenu() {
    std::cout << "\nLibrary Manager Menu\n";
    std::cout << "1. Display Menu.\n";
    std::cout << "2. Add Book.\n";
    std::cout << "3. Add Borrower.\n";
    std::cout << "4. Issue Book.\n";
    std::cout << "5. Return Book.\n";
    std::cout << "6. Display Inventory.\n";
    std::cout << "7. Display Borrowers.\n";
    std::cout << "8. Exit.\n";
}

int main() {
    LibraryManager manager;
    int choice = 0;

    displayMenu();
    while (choice != 8) {
        std::cout << "\nEnter your choice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        if (choice == 1) {
            displayMenu();
        } else if (choice == 2) {
            int id;
            std::string title;
            std::string author;
            std::cout << "Enter book ID: ";
            std::cin >> id;
            std::cin.ignore();
            std::cout << "Enter title: ";
            std::getline(std::cin, title);
            std::cout << "Enter author: ";
            std::getline(std::cin, author);
            if (manager.addBook(id, title, author)) {
                std::cout << "Book added.\n";
            } else {
                std::cout << "Book ID already exists.\n";
            }
        } else if (choice == 3) {
            int id;
            std::string name;
            std::cout << "Enter borrower ID: ";
            std::cin >> id;
            std::cin.ignore();
            std::cout << "Enter borrower name: ";
            std::getline(std::cin, name);
            if (manager.addBorrower(id, name)) {
                std::cout << "Borrower added.\n";
            } else {
                std::cout << "Borrower ID already exists.\n";
            }
        } else if (choice == 4) {
            int borrowerId;
            int bookId;
            std::cout << "Enter borrower ID: ";
            std::cin >> borrowerId;
            std::cout << "Enter book ID: ";
            std::cin >> bookId;
            manager.requestIssueBook(borrowerId, bookId);
        } else if (choice == 5) {
            int borrowerId;
            int bookId;
            std::cout << "Enter borrower ID: ";
            std::cin >> borrowerId;
            std::cout << "Enter book ID: ";
            std::cin >> bookId;
            manager.requestReturnBook(borrowerId, bookId);
        } else if (choice == 6) {
            manager.printInventory();
        } else if (choice == 7) {
            manager.printBorrowers();
        } else if (choice == 8) {
            std::cout << "Exiting...\n";
        } else {
            std::cout << "Invalid choice.\n";
        }
    }

    return 0;
}
