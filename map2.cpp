#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

// 记录当前数字是否已被使用。使用固定大小数组，最大支持到 1000 以内的 N。
// 如果 N 很大，需要动态分配或使用 unordered_set。
// 考虑到题目原约束 N=100，这里我们设定一个安全上限 1001。
bool visited[101]; 

// 存储找到的最大总和
long long max_total_reward = 0;

// 存储最大总和对应的数字链
vector<int> best_chain;

/**
 * 检查两个数之间是否满足整除关系
 * 题目要求：x 整除 y 或 y 整除 x
 * @param a 第一个数
 * @param b 第二个数
 * @return 如果 a 整除 b 或 b 整除 a，则返回 true
 */
bool is_connected(int a, int b) {
    if (a == b) return false; // 必须不同
    return (a % b == 0) || (b % a == 0);
}

/**
 * 深度优先搜索（DFS）+ 回溯
 * 寻找最大和的简单路径
 * @param u 当前节点（数字）
 * @param N 整数范围上限
 * @param current_sum 当前链的总和
 * @param current_chain 当前的数字链
 */
void dfs(int u, int N, long long current_sum, vector<int>& current_chain) {
    // 更新全局最大值
    if (current_sum > max_total_reward) {
        max_total_reward = current_sum;
        best_chain = current_chain;
        //cout<<"find better chain: ";
        //for(int x:best_chain) cout<<x<<" ";
        //cout<<endl<<" with sum "<<max_total_reward<<endl;
        
    }

    // 遍历所有可能的下一个节点 v (从 1 到 N)
    for (int v = 1; v <= N; ++v) {
        // 条件：v 必须未被访问 且 u 和 v 之间存在整除连接
        if (!visited[v] && is_connected(u, v)) {
            // 做出选择
            visited[v] = true;
            current_chain.push_back(v);
            
            // 递归探索
            dfs(v, N, current_sum + v, current_chain);

            // 撤销选择（回溯）
            current_chain.pop_back();
            visited[v] = false;
        }
    }
}

/**
 * 求解主函数
 * @param N 整数范围上限
 */
void solve(int N) {
    if (N < 1 || N > 1000) {
        cout << "N 的取值范围应在 1 到 1000 之间。" << endl;
        return;
    }
    
    // 初始化最大值和最佳路径
    max_total_reward = 0;
    best_chain.clear();
    
    // 我们需要以 1 到 N 中的每一个数作为起点 X1 进行枚举，以找到全局最优解
    for (int start_node = 1; start_node <= N; ++start_node) {
        // 重置 visited 数组
        fill(visited, visited + N + 1, false);
        
        // 初始化当前链和总和
        vector<int> current_chain;
        long long current_sum = 0;

        // 设置起点 X1
        visited[start_node] = true;
        current_chain.push_back(start_node);
        current_sum = start_node;

        // 开始 DFS
        dfs(start_node, N, current_sum, current_chain);
    }
    
    // 输出结果
    cout << "在 1 到 " << N << " 的范围内，最大化总奖励：" <<max_total_reward<< endl;
    //cout << "找到的最大总奖励为: " <<  << endl;
    
    if (!best_chain.empty()) {
        //cout << "对应的数字链为 (长度 " << best_chain.size() << "):" << endl;
        for (size_t i = 0; i < best_chain.size(); ++i) {
            cout << best_chain[i] << (i == best_chain.size() - 1 ? "" : ", ");
        }
        cout << endl;
    } else {
        cout << "未找到任何链。" << endl;
    }
}

int main() {
    int N;
    cout << "请输入整数 N (范围 1 到 1000): ";
    if (!(cin >> N)) {
        cout << "输入无效。" << endl;
        return 1;
    }
    
    // 示例调用：如果用户输入 N=100
    // solve(100); 
    for(int n=1;n<=N;n++)  solve(n);
    //solve(N);
    return 0;
}