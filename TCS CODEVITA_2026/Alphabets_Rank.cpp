#include <bits/stdc++.h>
using namespace std;
int nextGlyphId = 53;
unordered_map<int, int> mirrorMap;
unordered_map<int, int> waterMap;

int letterId(char ch)
{
    if (ch >= 'A' && ch <= 'Z')
        return ch - 'A' + 1;

    if (ch >= 'a' && ch <= 'z')
        return ch - 'a' + 27;

    return -1;
}

bool isValidId(int id)
{
    return id >= 1 && id <= 52;
}

int getMirror(int id)
{
    if (mirrorMap.count(id))
        return mirrorMap[id];

    if (!isValidId(id))
    {
        int result = nextGlyphId++;
        mirrorMap[id] = result;
        return result;
    }

    char ch;

    if (id <= 26)
        ch = char('A' + id - 1);
    else
        ch = char('a' + id - 27);

    string symmetric = "AHIMOTUVWYovwx";

    int result;

    if (symmetric.find(ch) != string::npos)
    {
        result = id;
    }
    else if (ch == 'b')
    {
        result = letterId('d');
    }
    else if (ch == 'd')
    {
        result = letterId('b');
    }
    else if (ch == 'p')
    {
        result = letterId('q');
    }
    else if (ch == 'q')
    {
        result = letterId('p');
    }
    else
    {
        result = nextGlyphId++;
    }

    mirrorMap[id] = result;
    return result;
}

int getWater(int id)
{
    if (waterMap.count(id))
        return waterMap[id];

    if (!isValidId(id))
    {
        int result = nextGlyphId++;
        waterMap[id] = result;
        return result;
    }

    char ch;

    if (id <= 26)
        ch = char('A' + id - 1);
    else
        ch = char('a' + id - 27);

    string symmetric = "BCDEHIOXox";

    int result;

    if (symmetric.find(ch) != string::npos)
    {
        result = id;
    }
    else if (ch == 'P')
    {
        result = letterId('b');
    }
    else if (ch == 'b')
    {
        result = letterId('P');
    }
    else if (ch == 'd')
    {
        result = letterId('q');
    }
    else if (ch == 'q')
    {
        result = letterId('d');
    }
    else if (ch == 'M')
    {
        result = letterId('W');
    }
    else if (ch == 'W')
    {
        result = letterId('M');
    }
    else if (ch == 'p')
    {
        result = letterId('b');
    }
    else
    {
        result = nextGlyphId++;
    }

    waterMap[id] = result;
    return result;
}

vector<vector<int>> mirrorRight(const vector<vector<int>>& a)
{
    int rows = a.size();
    int cols = a[0].size();

    vector<vector<int>> result(rows, vector<int>(cols * 2));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[i][j] = a[i][j];
            result[i][cols + j] = getMirror(a[i][cols - 1 - j]);
        }
    }

    return result;
}

vector<vector<int>> waterDown(const vector<vector<int>>& a)
{
    int rows = a.size();
    int cols = a[0].size();

    vector<vector<int>> result(rows * 2, vector<int>(cols));

    for (int i = 0; i < rows; i++)
    {
        result[i] = a[i];

        for (int j = 0; j < cols; j++)
        {
            result[rows + i][j] =
                getWater(a[rows - 1 - i][j]);
        }
    }

    return result;
}

vector<vector<int>> mirrorLeft(const vector<vector<int>>& a)
{
    int rows = a.size();
    int cols = a[0].size();

    vector<vector<int>> result(rows, vector<int>(cols * 2));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[i][j] = getMirror(a[i][cols - 1 - j]);
            result[i][cols + j] = a[i][j];
        }
    }

    return result;
}

vector<vector<int>> waterUp(const vector<vector<int>>& a)
{
    int rows = a.size();
    int cols = a[0].size();

    vector<vector<int>> result(rows * 2, vector<int>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[i][j] =
                getWater(a[rows - 1 - i][j]);
        }

        result[rows + i] = a[i];
    }

    return result;
}

int findRank(vector<vector<double>> matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int rank = 0;
    const double EPS = 1e-9;

    for (int col = 0; col < cols && rank < rows; col++)
    {
        int pivot = -1;

        for (int row = rank; row < rows; row++)
        {
            if (abs(matrix[row][col]) > EPS)
            {
                pivot = row;
                break;
            }
        }

        if (pivot == -1)
            continue;

        swap(matrix[rank], matrix[pivot]);

        double divisor = matrix[rank][col];

        for (int j = col; j < cols; j++)
        {
            matrix[rank][j] /= divisor;
        }

        for (int row = 0; row < rows; row++)
        {
            if (row != rank)
            {
                double factor = matrix[row][col];

                if (abs(factor) > EPS)
                {
                    for (int j = col; j < cols; j++)
                    {
                        matrix[row][j] -=
                            factor * matrix[rank][j];
                    }
                }
            }
        }

        rank++;
    }

    return rank;
}

void solve()
{
    int n, m;

    if (!(cin >> n >> m))
    {
        cout << -1;
        return;
    }

    if (n < 1 || n > 10 || m < 1 || m > 10)
    {
        cout << -1;
        return;
    }

    vector<vector<int>> grid(n, vector<int>(m));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            string s;
            cin >> s;

            if (s.length() != 1)
            {
                cout << -1;
                return;
            }

            int id = letterId(s[0]);

            if (id == -1)
            {
                cout << -1;
                return;
            }

            grid[i][j] = id;
        }
    }

    int operations;
    cin >> operations;

    if (operations < 1 || operations > 8)
    {
        cout << -1;
        return;
    }

    for (int i = 0; i < operations; i++)
    {
        int operation = i % 4;

        if (operation == 0)
            grid = mirrorRight(grid);
        else if (operation == 1)
            grid = waterDown(grid);
        else if (operation == 2)
            grid = mirrorLeft(grid);
        else
            grid = waterUp(grid);
    }

    int rows = grid.size();
    int cols = grid[0].size();

    vector<vector<double>> matrix(
        rows, vector<double>(cols, 0.0)
    );

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            matrix[i][j] =
                isValidId(grid[i][j]) ? 0.0 : 1.0;
        }
    }

    cout << findRank(matrix);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    try
    {
        solve();
    }
    catch (...)
    {
        cout << -1;
    }

    return 0;
}
