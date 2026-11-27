#include <bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> mem(n, 0);
    vector<bool> retired(205, false);
    string op, result = "";
    for (int t = 0; t < q; t++)
    {
        cin >> op;
        if (op == "ALLOCATE")
        {
            int id, sz;
            cin >> id >> sz;
            int first = -1, last = -1;
            for (int i = 0; i < n; i++)
            {
                if (mem[i] == id)
                {
                    if (first == -1)
                        first = i;
                    last = i;
                }
            }
            if (first != -1)
            {
                if (last + sz < n)
                {
                    bool valid = true;
                    for (int i = last + 1; i <= last + sz; i++)
                    {
                        if (mem[i] != 0)
                        {
                            valid = false;
                            break;
                        }
                    }
                    if (valid)
                    {
                        for (int i = last + 1; i <= last + sz; i++)
                            mem[i] = id;
                    }
                }
            }
            else if (id >= 0 && id < 205 && !retired[id])
            {
                int cnt = 0;
                for (int i = 0; i < n; i++)
                {
                    if (mem[i] == 0)
                    {
                        cnt++;
                        if (cnt == sz)
                        {
                            for (int j = i - sz + 1; j <= i; j++)
                                mem[j] = id;
                            break;
                        }
                    }
                    else
                        cnt = 0;
                }
            }
        }
        else if (op == "FREE")
        {
            int id, sz;
            cin >> id >> sz;
            int total = 0;
            for (int x : mem)
            {
                if (x == id)
                    total++;
            }
            if (total > 0 && sz <= total)
            {
                int rem = sz;
                for (int i = n - 1; i >= 0 && rem > 0; i--)
                {
                    if (mem[i] == id)
                    {
                        mem[i] = 0;
                        rem--;
                    }
                }
                if (sz == total && id >= 0 && id < 205)
                    retired[id] = true;
            }
        }
        else if (op == "COMPACT")
        {
            int pos = 0;
            for (int i = 0; i < n; i++)
            {
                if (mem[i] != 0)
                    mem[pos++] = mem[i];
            }
            while (pos < n)
                mem[pos++] = 0;
        }
        else if (op == "REPORT")
        {
            int freeCount = 0, maxFree = 0, blocks = 0, current = 0;
            for (int i = 0; i < n; i++)
            {
                if (mem[i] == 0)
                {
                    freeCount++;
                    if (current == 0)
                        blocks++;
                    current++;
                    maxFree = max(maxFree, current);
                }
                else
                    current = 0;
            }
            result += to_string(freeCount) + " " + to_string(maxFree) + " " + to_string(blocks) + "\n";
        }
    }
    if (!result.empty())
        result.pop_back();
    cout << result;
    return 0;
}