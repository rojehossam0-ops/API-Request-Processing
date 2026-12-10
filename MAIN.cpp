#include <iostream>
#include <string>
using namespace std;

int readInt(string message) {
    int number;

    while (true) {
        cout << message;

        if (cin >> number) {
            return number;
        }

        if (cin.eof()) {
            return 0;
        }

        cout << "Invalid input. Please enter a number." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

struct Request {
    int id;
    string path;
    string status;
    string reason;

    Request() {
        id = 0;
        path = "";
        status = "QUEUED";
        reason = "";
    }

    Request(int requestId, string requestPath) {
        id = requestId;
        path = requestPath;
        status = "QUEUED";
        reason = "";
    }
};

struct Endpoint {
    int id;
    string path;
    string service;
    bool active;

    Endpoint() {
        id = 0;
        path = "";
        service = "";
        active = true;
    }

    Endpoint(int endpointId, string endpointPath, string serviceName, bool isActive) {
        id = endpointId;
        path = endpointPath;
        service = serviceName;
        active = isActive;
    }
};

struct StackNode {
    Request data;
    StackNode* next;

    StackNode(Request request) {
        data = request;
        next = nullptr;
    }
};

class FailedStack {
private:
    StackNode* top;
    int count;

public:
    FailedStack() {
        top = nullptr;
        count = 0;
    }

    ~FailedStack() {
        Request temp;
        while (pop(temp)) {
        }
    }

    bool isEmpty() {
        return top == nullptr;
    }

    int size() {
        return count;
    }

    void push(Request request) {
        StackNode* newNode = new StackNode(request);
        newNode->next = top;
        top = newNode;
        count++;
    }

    bool pop(Request& request) {
        if (isEmpty()) {
            return false;
        }

        StackNode* temp = top;
        request = top->data;
        top = top->next;

        delete temp;
        count--;
        return true;
    }

    bool peek(Request& request) {
        if (isEmpty()) {
            return false;
        }

        request = top->data;
        return true;
    }

    bool contains(int id) {
        StackNode* current = top;
        while (current != nullptr) {
            if (current->data.id == id) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool containsPath(string path) {
        StackNode* current = top;
        while (current != nullptr) {
            if (current->data.path == path) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void display() {
        if (isEmpty()) {
            cout << "Failed stack is empty." << endl;
            return;
        }

        cout << endl << "Failed Requests Stack:" << endl;
        StackNode* current = top;
        while (current != nullptr) {
            cout << "ID: " << current->data.id
                << " | Path: " << current->data.path
                << " | Reason: " << current->data.reason
                << endl;
            current = current->next;
        }
        cout << "Total failed requests: " << count << endl;
    }
};

struct QueueNode {
    Request data;
    QueueNode* next;

    QueueNode(Request request) {
        data = request;
        next = nullptr;
    }
};

class RequestQueue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    RequestQueue() {
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
    }

    ~RequestQueue() {
        Request temp;
        while (dequeue(temp)) {
        }
    }

    bool isEmpty() {
        return frontNode == nullptr;
    }

    int size() {
        return count;
    }

    void enqueue(Request request) {
        QueueNode* newNode = new QueueNode(request);

        if (isEmpty()) {
            frontNode = newNode;
            rearNode = newNode;
        }
        else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    bool dequeue(Request& request) {
        if (isEmpty()) {
            return false;
        }

        QueueNode* temp = frontNode;
        request = frontNode->data;
        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        }

        delete temp;
        count--;
        return true;
    }

    bool front(Request& request) {
        if (isEmpty()) {
            return false;
        }

        request = frontNode->data;
        return true;
    }

    bool contains(int id) {
        QueueNode* current = frontNode;
        while (current != nullptr) {
            if (current->data.id == id) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool containsPath(string path) {
        QueueNode* current = frontNode;
        while (current != nullptr) {
            if (current->data.path == path) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void display() {
        if (isEmpty()) {
            cout << "Request queue is empty." << endl;
            return;
        }

        cout << endl << "Incoming Requests Queue:" << endl;
        QueueNode* current = frontNode;
        while (current != nullptr) {
            cout << "ID: " << current->data.id
                << " | Path: " << current->data.path
                << " | Status: " << current->data.status
                << endl;
            current = current->next;
        }
        cout << "Total requests: " << count << endl;
    }
};

struct ListNode {
    Endpoint data;
    ListNode* next;

    ListNode(Endpoint endpoint) {
        data = endpoint;
        next = nullptr;
    }
};

class EndpointList {
private:
    ListNode* head;
    int count;

public:
    EndpointList() {
        head = nullptr;
        count = 0;
    }

    ~EndpointList() {
        ListNode* current = head;
        while (current != nullptr) {
            ListNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    bool isEmpty() {
        return head == nullptr;
    }

    int size() {
        return count;
    }

    Endpoint* findById(int id) {
        ListNode* current = head;
        while (current != nullptr) {
            if (current->data.id == id) {
                return &current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    Endpoint* findByPath(string path) {
        ListNode* current = head;
        while (current != nullptr) {
            if (current->data.path == path) {
                return &current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    bool insert(Endpoint endpoint) {
        if (endpoint.id <= 0 || endpoint.path.empty() || endpoint.service.empty()) {
            return false;
        }

        if (findById(endpoint.id) != nullptr || findByPath(endpoint.path) != nullptr) {
            return false;
        }

        ListNode* newNode = new ListNode(endpoint);
        newNode->next = head;
        head = newNode;
        count++;
        return true;
    }

    bool removeById(int id) {
        ListNode* current = head;
        ListNode* previous = nullptr;

        while (current != nullptr) {
            if (current->data.id == id) {
                if (previous == nullptr) {
                    head = current->next;
                }
                else {
                    previous->next = current->next;
                }

                delete current;
                count--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    bool updateActive(int id, bool active) {
        Endpoint* endpoint = findById(id);
        if (endpoint == nullptr) {
            return false;
        }

        endpoint->active = active;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "No endpoints available." << endl;
            return;
        }

        cout << endl << "Endpoints List:" << endl;
        ListNode* current = head;
        while (current != nullptr) {
            cout << "ID: " << current->data.id
                << " | Path: " << current->data.path
                << " | Service: " << current->data.service
                << " | Status: " << (current->data.active ? "ACTIVE" : "DISABLED")
                << endl;
            current = current->next;
        }
        cout << "Total endpoints: " << count << endl;
    }
};

struct TreeNode {
    Request data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(Request request) {
        data = request;
        left = nullptr;
        right = nullptr;
    }
};

class RequestBST {
private:
    TreeNode* root;
    int count;

    TreeNode* insertRec(TreeNode* node, Request request, bool& added) {
        if (node == nullptr) {
            added = true;
            count++;
            return new TreeNode(request);
        }

        if (request.id < node->data.id) {
            node->left = insertRec(node->left, request, added);
        }
        else if (request.id > node->data.id) {
            node->right = insertRec(node->right, request, added);
        }
        else {
            added = false;
        }

        return node;
    }

    TreeNode* searchRec(TreeNode* node, int id) {
        if (node == nullptr || node->data.id == id) {
            return node;
        }

        if (id < node->data.id) {
            return searchRec(node->left, id);
        }

        return searchRec(node->right, id);
    }

    TreeNode* findMin(TreeNode* node) {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    TreeNode* deleteRec(TreeNode* node, int id, bool& deleted) {
        if (node == nullptr) {
            return nullptr;
        }

        if (id < node->data.id) {
            node->left = deleteRec(node->left, id, deleted);
        }
        else if (id > node->data.id) {
            node->right = deleteRec(node->right, id, deleted);
        }
        else {
            deleted = true;

            if (node->left == nullptr) {
                TreeNode* temp = node->right;
                delete node;
                count--;
                return temp;
            }

            if (node->right == nullptr) {
                TreeNode* temp = node->left;
                delete node;
                count--;
                return temp;
            }

            TreeNode* successor = findMin(node->right);
            node->data = successor->data;

            bool dummy = false;
            node->right = deleteRec(node->right, successor->data.id, dummy);
        }

        return node;
    }

    void inorderRec(TreeNode* node) {
        if (node == nullptr) {
            return;
        }

        inorderRec(node->left);
        cout << "[ID: " << node->data.id
            << ", Path: " << node->data.path
            << ", Status: " << node->data.status
            << "] ";
        inorderRec(node->right);
    }

    void preorderRec(TreeNode* node) {
        if (node == nullptr) {
            return;
        }

        cout << "[ID: " << node->data.id
            << ", Path: " << node->data.path
            << "] ";
        preorderRec(node->left);
        preorderRec(node->right);
    }

    void copyRec(TreeNode* node, Request arr[], int& index) {
        if (node == nullptr) {
            return;
        }

        arr[index++] = node->data;
        copyRec(node->left, arr, index);
        copyRec(node->right, arr, index);
    }

    void clearRec(TreeNode* node) {
        if (node == nullptr) {
            return;
        }

        clearRec(node->left);
        clearRec(node->right);
        delete node;
    }

public:
    RequestBST() {
        root = nullptr;
        count = 0;
    }

    ~RequestBST() {
        clearRec(root);
    }

    bool isEmpty() {
        return root == nullptr;
    }

    int size() {
        return count;
    }

    bool insert(Request request) {
        bool added = false;
        root = insertRec(root, request, added);
        return added;
    }

    Request* search(int id) {
        TreeNode* result = searchRec(root, id);
        if (result == nullptr) {
            return nullptr;
        }
        return &result->data;
    }

    bool remove(int id) {
        bool deleted = false;
        root = deleteRec(root, id, deleted);
        return deleted;
    }

    void copyAll(Request arr[], int& index) {
        copyRec(root, arr, index);
    }

    void showInorder() {
        if (isEmpty()) {
            cout << "BST is empty." << endl;
            return;
        }

        cout << endl << "Inorder Traversal:" << endl;
        inorderRec(root);
        cout << endl;
    }

    void showPreorder() {
        if (isEmpty()) {
            cout << "BST is empty." << endl;
            return;
        }

        cout << endl << "Preorder Traversal:" << endl;
        preorderRec(root);
        cout << endl;
    }
};

void insertionSort(Request arr[], int n) {
    for (int i = 1; i < n; i++) {
        Request key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j].id > key.id) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int binarySearch(Request arr[], int n, int target) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid].id == target) {
            return mid;
        }
        if (arr[mid].id < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return -1;
}

void showStatistics(EndpointList& endpoints, RequestQueue& queue, FailedStack& failedStack, RequestBST& bst) {
    cout << endl << "--- SYSTEM STATISTICS ---" << endl;
    cout << "Endpoints: " << endpoints.size() << endl;
    cout << "Incoming Requests: " << queue.size() << endl;
    cout << "Failed Requests: " << failedStack.size() << endl;
    cout << "BST Records: " << bst.size() << endl;

    cout << endl << "Empty Status:" << endl;
    cout << "Endpoints: " << (endpoints.isEmpty() ? "Empty" : "Not Empty") << endl;
    cout << "Queue: " << (queue.isEmpty() ? "Empty" : "Not Empty") << endl;
    cout << "Failed Stack: " << (failedStack.isEmpty() ? "Empty" : "Not Empty") << endl;
    cout << "BST: " << (bst.isEmpty() ? "Empty" : "Not Empty") << endl;
    cout << "-------------------------" << endl;
}

int main() {
    EndpointList endpoints;
    RequestQueue queue;
    FailedStack failedStack;
    RequestBST bst;

    endpoints.insert(Endpoint(1, "auth", "AuthService", true));
    endpoints.insert(Endpoint(2, "payment", "PaymentService", false));

    int choice = -1;

    while (choice != 0 && !cin.eof()) {
        cout << endl << "----------------------------------------" << endl;
        cout << "  128: API REQUEST PROCESSING SIMULATOR" << endl;
        cout << "----------------------------------------" << endl;
        cout << "1. Add Endpoint" << endl;
        cout << "2. Delete Endpoint" << endl;
        cout << "3. Show Endpoints" << endl;
        cout << "4. Add Request to Queue" << endl;
        cout << "5. Process Next Request" << endl;
        cout << "6. Show Request Queue" << endl;
        cout << "7. Show Failed Requests" << endl;
        cout << "8. Retry Last Failed Request" << endl;
        cout << "9. Search Request in BST" << endl;
        cout << "10. Delete Request from BST" << endl;
        cout << "11. Show BST Traversals" << endl;
        cout << "12. Sort Requests and Binary Search" << endl;
        cout << "13. Update Endpoint Status" << endl;
        cout << "14. Show System Statistics" << endl;
        cout << "0. Exit" << endl;
        cout << "----------------------------------------" << endl;

        choice = readInt("Enter your choice: ");

        if (cin.eof()) {
            break;
        }

        if (choice == 1) {
            int id = readInt("Enter Endpoint ID: ");
            if (cin.eof()) break;
            if (id <= 0) {
                cout << "ID must be positive." << endl;
                continue;
            }

            string path, service;
            cout << "Enter Path: ";
            if (!(cin >> path)) break;
            cout << "Enter Service Name: ";
            if (!(cin >> service)) break;

            int active = readInt("Active? (1=Yes, 0=No): ");
            if (cin.eof()) break;
            if (active != 0 && active != 1) {
                cout << "Please enter 0 or 1." << endl;
                continue;
            }

            Endpoint endpoint(id, path, service, active == 1);
            if (endpoints.insert(endpoint)) {
                cout << "Endpoint added successfully." << endl;
            }
            else {
                cout << "Cannot add endpoint. ID or path already exists." << endl;
            }
        }
        else if (choice == 2) {
            int id = readInt("Enter Endpoint ID: ");
            if (cin.eof()) break;
            Endpoint* endpoint = endpoints.findById(id);

            if (endpoint == nullptr) {
                cout << "Endpoint not found." << endl;
            }
            else if (queue.containsPath(endpoint->path) || failedStack.containsPath(endpoint->path)) {
                cout << "Cannot delete this endpoint." << endl;
                cout << "It is being used by pending or failed requests." << endl;
            }
            else {
                endpoints.removeById(id);
                cout << "Endpoint deleted successfully." << endl;
            }
        }
        else if (choice == 3) {
            endpoints.display();
        }
        else if (choice == 4) {
            int id = readInt("Enter Request ID: ");
            if (cin.eof()) break;
            if (id <= 0) {
                cout << "Request ID must be positive." << endl;
                continue;
            }

            string path;
            cout << "Enter Request Path: ";
            if (!(cin >> path)) break;

            if (path.empty()) {
                cout << "Path cannot be empty." << endl;
                continue;
            }

            Request request(id, path);
            if (bst.insert(request)) {
                queue.enqueue(request);
                cout << "Request added to queue successfully." << endl;
            }
            else {
                cout << "This Request ID already exists." << endl;
            }
        }
        else if (choice == 5) {
            Request request;
            if (!queue.dequeue(request)) {
                cout << "No requests available in the queue." << endl;
                continue;
            }

            Endpoint* endpoint = endpoints.findByPath(request.path);
            Request* treeRequest = bst.search(request.id);

            if (endpoint == nullptr) {
                request.status = "FAILED";
                request.reason = "Endpoint not found";
                failedStack.push(request);
                cout << "Request #" << request.id << " failed: Endpoint not found." << endl;
            }
            else if (!endpoint->active) {
                request.status = "FAILED";
                request.reason = "Endpoint inactive";
                failedStack.push(request);
                cout << "Request #" << request.id << " failed: Endpoint is disabled." << endl;
            }
            else {
                request.status = "PROCESSED";
                request.reason = "";
                cout << "Request #" << request.id << " processed successfully by " << endpoint->service << "." << endl;
            }

            if (treeRequest != nullptr) {
                treeRequest->status = request.status;
                treeRequest->reason = request.reason;
            }
        }
        else if (choice == 6) {
            queue.display();
        }
        else if (choice == 7) {
            failedStack.display();
        }
        else if (choice == 8) {
            Request request;
            if (!failedStack.peek(request)) {
                cout << "There are no failed requests." << endl;
            }
            else {
                Request* treeRequest = bst.search(request.id);
                if (treeRequest == nullptr) {
                    cout << "Cannot retry: Request record not found in BST." << endl;
                }
                else {
                    cout << "Retrying request #" << request.id << endl;
                    failedStack.pop(request);

                    request.status = "QUEUED";
                    request.reason = "";
                    queue.enqueue(request);

                    treeRequest->status = "QUEUED";
                    treeRequest->reason = "";

                    cout << "Request moved back to the queue." << endl;
                    cout << "It will be checked again when processed." << endl;
                }
            }
        }
        else if (choice == 9) {
            int id = readInt("Enter Request ID: ");
            if (cin.eof()) break;
            Request* request = bst.search(id);

            if (request == nullptr) {
                cout << "Request not found." << endl;
            }
            else {
                cout << endl << "Request Information:" << endl;
                cout << "ID: " << request->id << endl;
                cout << "Path: " << request->path << endl;
                cout << "Status: " << request->status << endl;
                if (!request->reason.empty()) {
                    cout << "Reason: " << request->reason << endl;
                }
            }
        }
        else if (choice == 10) {
            int id = readInt("Enter Request ID to delete: ");
            if (cin.eof()) break;
            if (queue.contains(id) || failedStack.contains(id)) {
                cout << "Cannot delete this request." << endl;
                cout << "It is still in the queue or failed stack." << endl;
            }
            else if (bst.remove(id)) {
                cout << "Request deleted from BST." << endl;
            }
            else {
                cout << "Request not found." << endl;
            }
        }
        else if (choice == 11) {
            bst.showInorder();
            bst.showPreorder();
        }
        else if (choice == 12) {
            int n = bst.size();
            if (n == 0) {
                cout << "There are no requests to sort." << endl;
            }
            else {
                Request* arr = new Request[n];
                int index = 0;
                bst.copyAll(arr, index);

                insertionSort(arr, n);

                cout << endl << "Sorted Requests:" << endl;
                for (int i = 0; i < n; i++) {
                    cout << "ID: " << arr[i].id
                        << " | Path: " << arr[i].path
                        << " | Status: " << arr[i].status
                        << endl;
                }

                cout << endl;
                int target = readInt("Enter Request ID to search: ");
                if (cin.eof()) {
                    delete[] arr;
                    break;
                }
                int position = binarySearch(arr, n, target);

                if (position != -1) {
                    cout << "Request found!" << endl;
                    cout << "Position: " << position << endl;
                    cout << "Path: " << arr[position].path << endl;
                    cout << "Status: " << arr[position].status << endl;
                }
                else {
                    cout << "Request ID not found." << endl;
                }

                delete[] arr;
            }
        }
        else if (choice == 13) {
            int id = readInt("Enter Endpoint ID: ");
            if (cin.eof()) break;
            Endpoint* endpoint = endpoints.findById(id);

            if (endpoint == nullptr) {
                cout << "Endpoint not found." << endl;
            }
            else {
                cout << "Current Status: " << (endpoint->active ? "ACTIVE" : "DISABLED") << endl;
                int active = readInt("Enter New Status (1=Active, 0=Disabled): ");
                if (cin.eof()) break;

                if (active != 0 && active != 1) {
                    cout << "Invalid status. Enter 0 or 1." << endl;
                }
                else {
                    endpoints.updateActive(id, active == 1);
                    cout << "Endpoint status updated successfully." << endl;
                }
            }
        }
        else if (choice == 14) {
            showStatistics(endpoints, queue, failedStack, bst);
        }
        else if (choice == 0) {
            cout << "Thank you for using the simulator." << endl;
        }
        else {
            cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}