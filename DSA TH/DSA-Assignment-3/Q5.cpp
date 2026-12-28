#include <iostream>
#include <cstdlib>

using namespace std;

class Planner
{
public:
    int n, T, L;

    int credits[12];
    int core[12];
    int graph[12][12];

    int selected[12];
    int semester[12];

    int bestSemester[12];
    int bestMask;
    int bestK;
    int bestExtra;

    int totalCredits;

    int closure(int mask, int i)
    {
        if (mask & (1 << i))
            return mask;

        mask |= (1 << i);

        for (int j = 0; j < n; j++)
        {
            if (graph[j][i] == 1)
                mask = closure(mask, j);
        }

        return mask;
    }

    bool valid(int mask)
    {
        int sum = 0;

        for (int i = 0; i < n; i++)
        {
            if (mask & (1 << i))
                sum += credits[i];
        }

        return sum >= T;
    }

    int getCredits(int mask)
    {
        int sum = 0;

        for (int i = 0; i < n; i++)
        {
            if (mask & (1 << i))
                sum += credits[i];
        }

        return sum;
    }

    bool prerequisitesDone(int i, int sem)
    {
        for (int j = 0; j < n; j++)
        {
            if (graph[j][i] == 1)
            {
                if (semester[j] == 0 || semester[j] >= sem)
                    return false;
            }
        }

        return true;
    }

    bool schedule(int mask, int k, int pos)
    {
        if (pos == n)
            return true;

        if (!(mask & (1 << pos)))
        {
            semester[pos] = -1;

            if (schedule(mask, k, pos + 1))
                return true;

            return false;
        }

        for (int s = 1; s <= k; s++)
        {
            if (!prerequisitesDone(pos, s))
                continue;

            int sum = credits[pos];

            for (int j = 0; j < pos; j++)
            {
                if (semester[j] == s)
                    sum += credits[j];
            }

            if (sum > L)
                continue;

            semester[pos] = s;

            if (schedule(mask, k, pos + 1))
                return true;

            semester[pos] = 0;
        }

        return false;
    }

    void generate()
    {
        for (int i = 0; i < n; i++)
        {
            credits[i] = rand() % 8 + 1;
            core[i] = rand() % 2;

            for (int j = 0; j < n; j++)
                graph[i][j] = 0;
        }

        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                graph[i][j] = rand() % 2;
            }
        }
    }

    void displayCourses()
    {
        cout << "\nCourses\n";

        for (int i = 0; i < n; i++)
        {
            cout << "ID: " << i + 1
                 << " Credits: " << credits[i]
                 << " Type: ";

            if (core[i])
                cout << "Core";
            else
                cout << "Elective";

            cout << " Prerequisites: ";

            bool found = false;

            for (int j = 0; j < n; j++)
            {
                if (graph[j][i])
                {
                    cout << j + 1 << " ";
                    found = true;
                }
            }

            if (!found)
                cout << "None";

            cout << endl;
        }
    }

    void run()
    {
        cout << "Enter N: ";
        cin >> n;

        cout << "Enter T: ";
        cin >> T;

        L = 8;

        srand(1);

        generate();

        displayCourses();

        int required = 0;

        for (int i = 0; i < n; i++)
        {
            if (core[i])
                required = closure(required, i);
        }

        int requiredCredits = getCredits(required);

        int bestExtra = 1000000;
        int bestK = 1000000;
        bestMask = 0;

        int limit = 1 << n;

        for (int mask = 0; mask < limit; mask++)
        {
            if ((mask & required) != required)
                continue;

            int full = mask;

            for (int i = 0; i < n; i++)
            {
                if (mask & (1 << i))
                    full = closure(full, i);
            }

            int sum = getCredits(full);

            if (sum < T && requiredCredits < T)
                continue;

            if (requiredCredits >= T && full != required)
                continue;

            int extra = sum - T;

            for (int k = 1; k <= n; k++)
            {
                for (int i = 0; i < n; i++)
                    semester[i] = 0;

                if (schedule(full, k, 0))
                {
                    if (k < bestK ||
                        (k == bestK && extra < bestExtra))
                    {
                        bestK = k;
                        bestExtra = extra;
                        bestMask = full;

                        for (int i = 0; i < n; i++)
                            bestSemester[i] = semester[i];
                    }

                    break;
                }
            }
        }

        if (bestMask == 0)
        {
            cout << "No valid schedule found\n";
            return;
        }

        cout << "\nSemester Plan\n";

        for (int s = 1; s <= bestK; s++)
        {
            int sum = 0;

            cout << "Semester " << s << ": ";

            for (int i = 0; i < n; i++)
            {
                if (bestSemester[i] == s)
                {
                    cout << i + 1 << " ";
                    sum += credits[i];
                }
            }

            cout << "(" << sum << " credits)\n";
        }

        cout << "Total Credits: "
             << getCredits(bestMask) << endl;

        cout << "Credits Above T: "
             << bestExtra << endl;
    }
};

int main()
{
    Planner p;
    p.run();

    return 0;
}