#include <iostream>
#include <vector>
#include <sstream>

#include "AVLtrees.hpp"
#include "Graphs.hpp"

using namespace std;


int main(){
    Network social_media;

    cout << "Welcome to the Social Media Network Simulator!" << endl;

    cout <<
    "You can: \n1. ADD_USER <username> \t\t\t\t\t: Adds a user with the given username in the network." << endl <<
    "2. ADD_FRIEND <username1> <username2> \t\t\t: Makes two users with the given usernames friends, if not already." << endl <<
    "3. LIST_FRIENDS <username> \t\t\t\t: Lists all the friends of a user with the given username. "<< endl <<
    "4. SUGGEST_FRIENDS <username> \t\t\t\t: Suggests friends to a user with the given username on the basis of mutuals." << endl << 
    "5. DEGREES_OF_SEPARATION <username1> <username2> \t: Tells how far 2 users with the given names are separated." << endl <<
    "6. ADD_POST <username> <content> \t\t\t: Adds a post from the given username's account." << endl <<
    "7. OUTPUT_POSTS <username> <N> \t\t\t\t: Lists the last N posts done by the given user." << endl ;
    cout << "***Type EXIT to exit.***" << endl;

    cout <<" ***REMEMBER: USERNAMES CONTAINING SPACES WILL BECOME INVALID AND FUNCTION WILL NOT WORK PROPERLY!***" << endl << endl;
    
    cout <<"P.S. - Add the content to the posts without the quotation marks, otherwise they will be included" << endl;

    while (true){

        cout << "Type a function: ";
        string input;
        getline(cin, input);

        stringstream s(input);

        string function;
        s >> function;
        transform(function.begin(), function.end(), function.begin(), ::tolower);

        //cout << function;
        

        if (function == "add_user"){
            string username;
            s >> username;

            social_media.ADD_USER(username);
            
        }
        else if (function == "add_friend"){
            string username1, username2;
            s >> username1 >> username2;

            social_media.ADD_FRIEND(username1, username2);
            

        }
        else if (function == "list_friends"){
            string username;
            s >> username;

            social_media.LIST_FRIENDS(username);
            

        }
        else if (function == "suggest_friends"){
            string username;
            int n;

            s >> username;
            s >> n;

            social_media.SUGGEST_FRIENDS(username, n);
        }
        else if (function == "degrees_of_separation"){
            string username1, username2;
            s >> username1 >> username2;

            int separation = social_media.DEGREES_OF_SEPARATION(username1, username2);

            if (separation == 0){
                cout << "SAME USER!" << endl;
            }
            else if(separation == -1){
                cout << -1 << endl;
            }
            
            cout << "Degree of separation: " <<  separation << endl;
            

        }
        else if (function == "add_post"){
            string username;
            s >> username;

            string content;
            getline(s, content);
            
            social_media.USER_POST_ADD(username, content);
            

        }
        else if (function == "output_posts"){
            string username;
            s >> username;

            int n;
            s >> n; 

            social_media.USER_POSTS_SHOW(username, n);
            
        }
        else if (function == "exit"){
            cout << "Thanks for using the social media simulator!" << endl;
            break;
        }
        else{
            cout << "Invalid function entered!" << endl;
            
        }

        cout << endl;
    }

}
