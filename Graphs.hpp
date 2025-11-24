#ifndef GRAPHS_HPP
#define GRAPHS_HPP

#include "AVLtrees.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>    //hash map
#include <algorithm> // Required for std::transform
#include <cctype>    // Required for ::tolower
#include <queue>    // For doing a BFS search to find the shortest path length between two vertices
#include <unordered_set>    //for suggest friends function, to store direct friends list

using namespace std;

struct GraphNode{
    string name;
    vector<GraphNode*> friends;
    PostTree* userposts;

    GraphNode(string s){
        name = s;
        userposts = new PostTree();
        friends = vector<GraphNode*>();
    }

};

class Network{
private:
    unordered_map <string, GraphNode*> hashtable;

    bool exists(string &username){
        if (hashtable.count(username) != 0){
            return true;
        }
        else{
            return false;
        }
    }

    string returnLowercase(string &username){
        string lowercase;
        lowercase.resize(username.size());

        transform(username.begin(), username.end(), lowercase.begin(), ::tolower);

        return lowercase;
    }

    int degreesOfSeparationHelper(string u1, string &u2, int layer, queue <pair<string,int>> &bfs_queue, unordered_map <string, bool> &visited){
        
        bfs_queue.push({u1, layer});

        visited[u1] = true;

        while (!bfs_queue.empty()){
            auto [current, depth] = bfs_queue.front();
            bfs_queue.pop();

            if (current == u2){
                return depth;
            }
            

            for (auto &socialFriend: hashtable[current]->friends){
                string lower = returnLowercase(socialFriend->name);
                if (!visited[lower]){
                    visited[lower] = true;
                    bfs_queue.push({lower, depth+1});
                }
            }
        }


        return -1;

    }

public:
    Network(){

    };

    ~Network(){

    };
    void ADD_USER(string username){
        string lowercase = returnLowercase(username);

        if (exists(lowercase)){
            cout << "User already exists!" << endl;
            return;
        }
        
        hashtable[lowercase] = new GraphNode(lowercase);

        cout << "New user " << lowercase << " added!" << endl;
        return;
    }

    void ADD_FRIEND(string username1, string username2){
        string lowercase1 = returnLowercase(username1), lowercase2 = returnLowercase(username2);

        if (lowercase1 == lowercase2){
            cout << "Can't friend yourself!";
            return;
        }

        if (!exists(lowercase1) || !exists(lowercase2)){
            cout << "One or more of the given users do not exist!" << endl;
            return;
        }

        if (hashtable[lowercase1]->friends.size() < hashtable[lowercase2]->friends.size()){
            int it = hashtable[lowercase1]->friends.size();

            for (int i = 0; i < it; i++){
                if (hashtable[lowercase1]->friends[i]->name == lowercase2){
                    cout << "Already Friends!" << endl;
                    return;
                }
            }
        }
        else {
            int it = hashtable[lowercase2]->friends.size();

            for (int i = 0; i < it; i++){
                if (hashtable[lowercase2]->friends[i]->name == lowercase1){
                    cout << "Already Friends!" << endl;
                    return;
                }
            }
        }
        hashtable[lowercase1]->friends.emplace_back(hashtable[lowercase2]);
        hashtable[lowercase2]->friends.emplace_back(hashtable[lowercase1]);


        cout << lowercase1 << " and " << lowercase2 << " are now friends!" << endl;
        return;

    }

    void LIST_FRIENDS(string username){
        string lowercase = returnLowercase(username);

        if (!exists(lowercase)){
            cout << "User does not exist!" << endl;
            return;
        }

        vector<string> friend_names;
        int friendcount = hashtable[lowercase]->friends.size();

        if (friendcount == 0){
            cout << "No friends! :(" << endl;
            return;
        }

        for (int i = 0; i < friendcount; i++){
            friend_names.emplace_back(hashtable[lowercase]->friends[i]->name);
        }

        sort(friend_names.begin(), friend_names.end());

        for (int i = 0; i < friendcount; i ++){
            cout << friend_names[i] << endl;
        }
        cout << "All friends listed." << endl;
    }

    int DEGREES_OF_SEPARATION(string username1, string username2){
        string lowercase1 = returnLowercase(username1), lowercase2 = returnLowercase(username2);
        if (!exists(lowercase1) || !exists(lowercase2)){
            cout << "One or more of the given users do not exist!" << endl;
            return -1;
        }

        queue <pair<string,int>> bfs_queue;
        int layer = 0;

        unordered_map <string, bool> visited;

        layer = degreesOfSeparationHelper(lowercase1, lowercase2, layer, bfs_queue, visited);

        return layer;

    }


    void SUGGEST_FRIENDS(string username, int n){
        string lowercase = returnLowercase(username);

        if (!exists(lowercase)){
            cout << "User does not exist!" << endl;
            return;
        }
        if (n <=0){
            return;
        }

        
        GraphNode* current_user = hashtable[lowercase];

        //STORES LIST OF FRIENDS OF THE USER IN HASHMAP FOR EASY ACCESS
        unordered_set <string> curr_friends;

        unordered_map <string, int> mutual_friends;

        //inserting currently existing friends in hashtable curr_friends for a fast lookup
        for (int i = 0; i < current_user->friends.size(); i ++){
            curr_friends.insert(current_user->friends[i]->name);
        }
        curr_friends.insert(lowercase);

        for (auto &friendNode : current_user->friends){
            for (auto &mutual_friend : friendNode->friends){
                if (curr_friends.count(mutual_friend->name) != 0){
                    continue;
                }

                mutual_friends[mutual_friend->name]++;
            }
        }

        vector <pair<string, int>> candidates(mutual_friends.begin(), mutual_friends.end());

        sort(candidates.begin(), candidates.end(), [](auto &a, auto &b){
            if (a.second>b.second) return a.second > b.second;
            return a.first < b. first;
        });

        

        for (int i = 0; i < candidates.size() && i < n; i ++){
            cout << "Username: " << candidates[i].first << ", Mutual Friends with: " << candidates[i].second << endl;
        }

        cout << "Mutuals printed" << endl;

        return;
    }


    void USER_POST_ADD(string username, string content){
        string lowercase = returnLowercase(username);

        if (hashtable.count(lowercase)==0){
            cout << "User does not exist!" << endl;
            return;
        }

        hashtable[lowercase]->userposts->add_post(content);

        cout << "Sucessfully Posted." << endl;
    }

    void USER_POSTS_SHOW(string username, int n){
        string lowercase = returnLowercase(username);

        if (hashtable.count(lowercase)==0){
            cout << "User does not exist!" << endl;
            return;
        }

        cout << "Recent Posts: " << endl;
        hashtable[lowercase]->userposts->outputPosts(n);
    }
};

#endif