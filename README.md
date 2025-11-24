# socialnet-simulator2025
This is a small project made as an assignment under the Data Structures and Algorithms course of my college. It simulates a basic Social Media Network with the help of custom Graphs to store friends and mutual connections, and AVL trees to store posts made by the users.

This is the Social Net Simulator Program!

SocialNet is a command-line simulator for a social network’s backend services.
It demonstrates the use of Graphs and AVL Trees to manage users, friendships, and user posts efficiently.

Each user is represented as a vertex in an undirected graph, and friendships are edges.
Each user also maintains their own AVL tree of posts, sorted by creation time.

To run this program, simply run the build.bat file (ensure all the files are in the same directory!).
An exe file of the form "myprogram.exe" gets created. Run!


| Command                                       | Description                                                                                                  |
| --------------------------------------------- | ------------------------------------------------------------------------------------------------------------ |
| ADD USER <username>                           | Adds a new user to the network.                                                                              |
| ADD FRIEND <username1> <username2>            | Creates a bidirectional friendship between users.                                                            |
| LIST FRIENDS <username>                       | Prints an alphabetically sorted list of a user’s friends.                                                    |
| SUGGEST FRIENDS <username> <N>                | Suggests up to N users who are friends-of-friends, ranked by mutual friends (descending) and alphabetically. |
| DEGREES OF SEPARATION <username1> <username2> | Returns the shortest friendship path length between two users (BFS-based).                                   |




| Command                           | Description                                          |
| --------------------------------- | ---------------------------------------------------- |
| ADD POST <username> "<content>" | Adds a new post to the user’s post tree (AVL-based). |
| OUTPUT POSTS <username> <N>     | Displays the most recent N posts (or all if N = -1). |


Data Structures Used:

Graph (Adjacency List): for managing friendships and user connectivity.
AVL Tree: for storing user posts efficiently in time order.
Hash Map: for quick lookups and assigning users to correct nodes.



Constraints:
1. Usernames CANNOT contain spaces. Can contain alphabets, numeric characters and special characters.
2. Two people CANNOT have same usernames.
3. Usernames are Case Insensitive. Automatically converted to lowercase.
4. OUTPUT_POSTS function automatically considers 0 if no N is given.





