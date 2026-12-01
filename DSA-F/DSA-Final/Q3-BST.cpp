#include <iostream>
using namespace std;
class Node
{
public:
    Node *right;
    Node *left;
    string pid;
    int score, size;
    Node(int s, string id)
    {
        score = s;
        left = right = NULL;
        size = 1;
        pid = id;
    }
};
int getSize(Node *root)
{
    return root ? root->size : 0;
}
void updateSize(Node *root)
{
    root->size = 1 + getSize(root->left) + getSize(root->right);
}
Node *insert(Node *root, int s, string id)
{
    if (root == NULL)
    {
        return new Node(s, id);
    }
    if (s < root->score)
    {
        root->left = insert(root->left, s, id);
    }
    else if (s > root->score)
    {
        root->right = insert(root->right, s, id);
    }
    updateSize(root);
    return root;
}
void reverseInorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    reverseInorder(root->right);
    cout << root->pid << "   " << root->score << endl;
    reverseInorder(root->left);
}
int highest(Node *root)
{
    if (root == NULL)
    {
        return -1;
    }
    while (root != NULL && root->right != NULL)
    {
        root = root->right;
    }
    return root->score;
}

int lowest(Node *root)
{
    if (root == NULL)
    {
        return -1;
    }
    while (root != NULL && root->left != NULL)
    {
        root = root->left;
    }
    return root->score;
}
Node *kthPlayer(Node *root, int k)
{
    if (root == NULL || k <= 0 || k > root->size)
    {
        return NULL;
    }
    int rSize = getSize(root->right);
    if (k == rSize + 1)
    {
        return root;
    }
    if (k <= rSize)
    {
        return kthPlayer(root->right, k);
    }
    return kthPlayer(root->left, k - (rSize + 1));
}
Node *SearchRank(Node *root, int score)
{
    if (root == NULL)
    {
        return NULL;
    }
    if (score == root->score)
    {
        return root;
    }
    if (score < root->score)
    {
        return SearchRank(root->left, score);
    }
    if (score > root->score)
    {
        return SearchRank(root->right, score);
    }
}
void countHigher(Node *root, int score, int &count)
{
    if (root == NULL)
    {
        return;
    }
    if (root->score > score)
    {
        count += 1 + getSize(root->right);
        countHigher(root->left, score, count);
    }
    else if (root->score < score)
    {
        countHigher(root->right, score, count);
    }
    else
    {
        count += getSize(root->right);
    }
}

int main()
{
    Node *root = NULL;
    int n;

    cout << "Enter number of players: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        string id;
        int s;
        cout << "Enter Player ID and Score: ";
        cin >> id >> s;

        if (SearchRank(root, s) != NULL)
        {
            cout << "Score already exists. Enter a distinct score.\n";
            i--;
            continue;
        }
        root = insert(root, s, id);
    }

    cout << "\n--- Leaderboard (Descending Order) ---\n";
    cout << "ID   Score\n";
    reverseInorder(root);

    if (root != NULL)
    {
        cout << "\nHighest Score: " << highest(root) << endl;
        cout << "Lowest Score: " << lowest(root) << endl;
    }

    int k;
    cout << "\nEnter ranking K to search: ";
    cin >> k;

    Node *kth = kthPlayer(root, k);
    if (kth == NULL)
    {
        cout << "Invalid ranking K.\n";
    }
    else
    {
        cout << "Rank #" << k << " -> Player ID: " << kth->pid
             << ", Score: " << kth->score << endl;
    }

    int targetScore;
    cout << "\nEnter a player score to check ranking: ";
    cin >> targetScore;

    Node *found = SearchRank(root, targetScore);
    if (found == NULL)
    {
        cout << "Score " << targetScore << " is unavailable on the leaderboard.\n";
    }
    else
    {
        int higherCount = 0;
        countHigher(root, targetScore, higherCount);

        cout << "Player ID: " << found->pid << endl;
        cout << "Leaderboard Ranking: " << (higherCount + 1) << endl;
        cout << "Players with a higher score: " << higherCount << endl;
    }

    return 0;
}