#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <fstream>
using namespace std;

// 图的邻接表表示
// adj[i] 存储的是 i+1 的所有“邻居”
vector<int> adj[101];

// 记录当前数字是否已被使用
bool visited[101];

// 存储找到的最大总和
int max_total_reward = 0;

// 存储最大总和对应的数字链
vector<int> best_chain;

/**
 * 检查两个数之间是否满足整除关系
 * 题目要求：x 整除 y 或 y 整除 x
 * * @param a 第一个数
 * @param b 第二个数
 * @return 如果 a 整除 b 或 b 整除 a，则返回 true
 */
bool is_connected(int a, int b) {
    if (a == b) return false; // 必须不同
    return (a % b == 0) || (b % a == 0);
}
long long times=0;
/**
 * 深度优先搜索（DFS）+ 回溯
 * 寻找最大和的简单路径
 * * @param u 当前节点（数字）
 * @param current_sum 当前链的总和
 * @param current_chain 当前的数字链
 */

void dfs(int u, long long current_sum, vector<int>& current_chain) {
    // 更新全局最大值
    
    if (current_sum > max_total_reward) {
        max_total_reward = current_sum;
        best_chain = current_chain;
        cout<<"find better chain: ";
        for(int x:best_chain) cout<<x<<" ";
        cout<<endl<<" with sum "<<max_total_reward<<endl;
        
    }

    // 遍历当前节点 u 的所有邻居 v
    // 注意：在这里我们不使用预先构建的 adj 列表，而是动态检查连接，以确保只考虑未访问过的点
    for (int v = 1; v <= 100; ++v) {
        
        if (!visited[v] && is_connected(u, v)) {
            
            // 做出选择
            visited[v] = true;
            current_chain.push_back(v);
            
            // 递归探索
            dfs(v, current_sum + v, current_chain);

            // 撤销选择（回溯）
            current_chain.pop_back();
            visited[v] = false;
        }
    }
}

/**
 * 求解主函数
 */
void solve() {
    // 限制是 1 到 100
    
    // 我们需要以 1 到 100 中的每一个数作为起点 X1 进行枚举，以找到全局最优解
    for (int start_node = 1; start_node <= 100; ++start_node) {
        // 重置 visited 数组
        fill(visited, visited + 101, false);
        
        // 初始化当前链和总和
        vector<int> current_chain;
        int current_sum = 0;

        // 设置起点 X1
        visited[start_node] = true;
        current_chain.push_back(start_node);
        current_sum = start_node;

        // 开始 DFS
        dfs(start_node, current_sum, current_chain);
    }
    
    // 输出结果
    //ofstream("output.txt",ios::app)
    
    
    cout << "找到的最大总奖励为: " << max_total_reward << endl;
    
    if (!best_chain.empty()) {
        
        cout << "对应的数字链为: " << endl;
        for (size_t i = 0; i < best_chain.size(); ++i) {
            cout << best_chain[i] << (i == best_chain.size() - 1 ? "" : ", ");
        }
        cout << endl;
        
    } else {
        cout << "未找到任何链。" << endl;
    }

    // 验证：链的总和应该等于 max_total_reward
    long long check_sum = 0;
    for (int x : best_chain) {
        check_sum += x;
    }
    cout << "（总和验证: " << check_sum << "）" << endl;
}

int main() {
    // 为了提高效率，也可以提前构建 adj 列表
    // for (int i = 1; i <= 100; ++i) {
    //     for (int j = i + 1; j <= 100; ++j) {
    //         if (j % i == 0) {
    //             adj[i].push_back(j);
    //             adj[j].push_back(i); // 无向图
    //         }
    //     }
    // }
    // 在 DFS 中使用 adj[u] 替代动态 is_connected 检查

    solve();
    
    return 0;
}