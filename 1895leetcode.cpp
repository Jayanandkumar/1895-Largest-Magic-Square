#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int largestMagicSquare(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> rowSum(m, vector<int>(n + 1, 0));
        vector<vector<int>> colSum(n, vector<int>(m + 1, 0));

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                rowSum[i][j + 1] = rowSum[i][j] + grid[i][j];
            }
        }

        for (int j = 0; j < n; ++j) {
            for (int i = 0; i < m; ++i) {
                colSum[j][i + 1] = colSum[j][i] + grid[i][j];
            }
        }

        for (int k = min(m, n); k > 1; --k) {
            for (int r = 0; r <= m - k; ++r) {
                for (int c = 0; c <= n - k; ++c) {
                    if (isMagic(grid, rowSum, colSum, r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

private:
    bool isMagic(vector<vector<int>>& grid, vector<vector<int>>& rowSum, 
                 vector<vector<int>>& colSum, int r, int c, int k) {
        
        int target = rowSum[r][c + k] - rowSum[r][c];

        for (int i = 1; i < k; ++i) {
            if (rowSum[r + i][c + k] - rowSum[r + i][c] != target) return false;
        }

        for (int j = 0; j < k; ++j) {
            if (colSum[c + j][r + k] - colSum[c + j][r] != target) return false;
        }

        long long diag1 = 0;
        for (int i = 0; i < k; ++i) {
            diag1 += grid[r + i][c + i];
        }
        if (diag1 != target) return false;

        long long diag2 = 0;
        for (int i = 0; i < k; ++i) {
            diag2 += grid[r + i][c + k - 1 - i];
        }
        if (diag2 != target) return false;

        return true;
    }
};