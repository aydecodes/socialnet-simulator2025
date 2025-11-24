#ifndef AVLTREES_HPP 
#define AVLTREES_HPP

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct PostNode{
    string content;
    time_t created_timestamp;
    PostNode* left;
    PostNode* right;
    int height;

    PostNode(string s){
        content = s;
        time(&created_timestamp);
        left = nullptr;
        right = nullptr;
        height = 0;
    }
};


class PostTree{
private:
    PostNode* root;
    int post_count;

    int height(PostNode* N){
        if (N==nullptr){
            return -1;
        }
        else{
            return N->height;
        }
    }

    int getBalance(PostNode* N){
        return (height(N->left) - height(N->right));
    }

    PostNode* rightRotate(PostNode* y) {
        PostNode* x = y->left;
        PostNode* T2 = x->right;

        // Perform rotation
        x->right = y;
        y->left = T2;

        // Update heights
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        // Return new root
        return x;
    }

    PostNode* leftRotate(PostNode* y) {
        PostNode* x = y->right;
        PostNode* T2 = x->left;
        
        x->left = y;
        y->right = T2;
        
        y->height = max(height(y->right), height(y->left)) + 1;
        x->height = max(height(x->right), height(x->left)) + 1;
        
        return x;
    }

    PostNode* addPostHelper(PostNode* node, int curr_time, string s) {
        // Inserting
        if (node == nullptr)
            return new PostNode(s);

        if (curr_time < node->created_timestamp)
            node->left = addPostHelper(node->left, curr_time, s);
        else if (curr_time > node->created_timestamp)
            node->right = addPostHelper(node->right, curr_time, s);
        else 
            return node;

        node->height = 1 + max(height(node->left), height(node->right));

        int balance = getBalance(node);

        
        // Left Left Case
        if (balance > 1 && curr_time < node->left->created_timestamp)
            return rightRotate(node);

        // Right Right Case
        else if (balance < -1 && curr_time > node->right->created_timestamp){
            return leftRotate(node);
        }

        // Left Right Case
        else if (balance > 1 && getBalance(node->left) < 0){
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right Left Case
        else if (balance < -1 && getBalance(node->right) > 0){
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void outputPostsHelper(PostNode* curr_node, int &n){
        if (curr_node == nullptr){
            return;
        }

        outputPostsHelper(curr_node->right, n);
        if (n!=0){
            char* timeToPrint = ctime(&curr_node->created_timestamp);
            cout << "Posted at " << timeToPrint << curr_node->content << endl;
            n--;
        }
        else{
            return;
        }
        outputPostsHelper(curr_node->left, n);
        return;
    }

    void deleteTreeHelper(PostNode* curr_node){
        if (curr_node == nullptr){
            return;
        }
        deleteTreeHelper(curr_node->left);
        deleteTreeHelper(curr_node->right);
        delete curr_node;
        return;
    }
public:
    PostTree(){
        root = nullptr;
        post_count = 0;
    }

    ~PostTree(){
        deleteTreeHelper(root);
    }

    void add_post(string content){
        post_count+=1;
        time_t curr_time = time(&curr_time);
        root = addPostHelper(root, curr_time, content);
    }

    void outputPosts(int n){
        int printed = n;
        if (n == -1  || n > post_count){
            printed = post_count;
            outputPostsHelper(root, printed);
            cout << "Total posts less than the given query, all posts printed!" << endl;
        }
        else if (n ==0){
            cout << "0 posts printed!" << endl;
        }
        else{
            outputPostsHelper(root, printed);
            cout << n << " posts printed!" << endl;
        }
    }
};

#endif