#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <map>

using namespace std;

// 最大节点数
const int MAX_N = 100;

// 图的邻接表表示 (1-based indexing)
vector<int> adj[MAX_N + 1];

// 记录当前数字是否已被使用
bool visited[MAX_N + 1];

// 存储找到的最大总和
long long max_total_reward = 0;

// 存储最大总和对应的数字链
vector<int> best_chain;

// 记录所有节点的总和 (1 + 2 + ... + 100 = 5050)
const long long TOTAL_SUM_1_TO_100 = 5050;

/**
 * 预处理：构建图的邻接表
 */
void build_graph() {
    for (int i = 1; i <= MAX_N; ++i) {
        for (int j = i + 1; j <= MAX_N; ++j) {
            // i 整除 j 相当于 j % i == 0
            if (j % i == 0) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }
    
    // 启发式优化：将邻接表中的节点按**降序**排列，加速寻找高价值下界
    for (int i = 1; i <= MAX_N; ++i) {
        sort(adj[i].begin(), adj[i].end(), greater<int>());
    }
}

/**
 * 深度优先搜索（DFS）+ 分支限界剪枝
 * 寻找最大和的简单路径
 * @param u 当前节点（数字）
 * @param current_sum 当前链的总和
 * @param sum_of_visited_nodes 当前链中所有节点的总和 (用于计算剪枝上界)
 * @param current_chain 当前的数字链
 */
void dfs(int u, long long current_sum, long long sum_of_visited_nodes, vector<int>& current_chain) {
    // 1. 更新全局最大值
    if (current_sum > max_total_reward) {
        max_total_reward = current_sum;
        best_chain = current_chain;
        
        // 可选：实时输出发现的更优解
        cout << "Find better chain (Len: " << best_chain.size() << "): ";
        for(int x:best_chain) cout<<x<<" ";
        cout << " sum " << max_total_reward << endl;
        
    }

    // 2. 剪枝检查（分支限界 Branch and Bound）
    // 计算剩余未访问节点的最大可能总和：
    // Sum_Unvisited = TOTAL_SUM_1_TO_100 - sum_of_visited_nodes
    long long remaining_max_sum = TOTAL_SUM_1_TO_100 - sum_of_visited_nodes;
    
    // 上界估计 U = current_sum + remaining_max_sum
    // 如果上界 U 小于或等于当前找到的最大奖励，则剪枝
    if (current_sum + remaining_max_sum <= max_total_reward) {
        return; 
    }

    // 3. 遍历当前节点 u 的所有邻居 v (使用预构建的邻接表)
    for (int v : adj[u]) {
        if (!visited[v]) {
            // 做出选择
            visited[v] = true;
            current_chain.push_back(v);
            
            // 递归探索
            dfs(v, current_sum + v, sum_of_visited_nodes + v, current_chain);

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
    // 1. 预构建图结构
    build_graph();

    // 2. 以 1 到 100 中的每一个数作为起点 X1 进行枚举
    for (int start_node = 1; start_node <= MAX_N; ++start_node) {
        
        // 重置 visited 数组
        fill(visited + 1, visited + MAX_N + 1, false);
        
        // 初始化当前链和总和
        vector<int> current_chain;
        long long current_sum = 0;
        long long sum_of_visited_nodes = 0;

        // 设置起点 X1
        visited[start_node] = true;
        current_chain.push_back(start_node);
        current_sum = start_node;
        sum_of_visited_nodes = start_node;

        // 开始 DFS
        // 注意：即使是只有一个节点的链 (X1)，也要调用 DFS，以便有机会被更新为 max_total_reward
        dfs(start_node, current_sum, sum_of_visited_nodes, current_chain);
    }
    
    // 3. 输出结果
    cout << "最大总奖励为: " << max_total_reward << endl;
    
    if (!best_chain.empty()) {
        cout << "对应的数字链为 (长度: " << best_chain.size() << "): " << endl;
        for (size_t i = 0; i < best_chain.size(); ++i) {
            cout << best_chain[i] << (i == best_chain.size() - 1 ? "" : ", ");
        }
        cout << endl;
    } else {
        cout << "未找到任何链。" << endl;
    }
}

int main() {
    // 禁用同步，加速 IO
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    solve();
    
    return 0;
}