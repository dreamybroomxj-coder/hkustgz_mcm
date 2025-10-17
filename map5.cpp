#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <map>
#include <omp.h>
#include <mutex>
#include <chrono> // 引入计时库

using namespace std;

// 最大节点数上限
const int MAX_N_LIMIT = 100;
int N = 0; // 实际的节点数，由用户输入

// 图的邻接表表示 (1-based indexing)
// 数组大小固定为 MAX_N_LIMIT + 1
vector<int> adj[MAX_N_LIMIT + 1];

// 存储找到的最大总和 (共享变量)
volatile long long max_total_reward = 0; 

// 存储最大总和对应的数字链 (共享变量)
vector<int> best_chain;
mutex best_chain_mutex; // 互斥锁，用于保护 max_total_reward 和 best_chain

// 记录所有节点的总和 (1 + 2 + ... + N)，动态计算
long long TOTAL_SUM = 0;

// 记录程序开始时间
auto start_time = chrono::high_resolution_clock::now();

/**
 * 获取当前运行时间（秒）
 */
double get_elapsed_time() {
    auto current_time = chrono::high_resolution_clock::now();
    return chrono::duration<double>(current_time - start_time).count();
}

/**
 * 预处理：构建图的邻接表
 */
void build_graph() {
    // 1. 计算 TOTAL_SUM (1 + 2 + ... + N)
    TOTAL_SUM = (long long)N * (N + 1) / 2;

    // 2. 清空邻接表（应对多次调用或安全考虑）
    for (int i = 1; i <= MAX_N_LIMIT; ++i) {
        adj[i].clear();
    }
    
    // 3. 构建图
    for (int i = 1; i <= N; ++i) {
        for (int j = i + 1; j <= N; ++j) {
            // i 整除 j 相当于 j % i == 0
            if (j % i == 0) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }
    
    // 4. 启发式优化：降序排列
    for (int i = 1; i <= N; ++i) {
        sort(adj[i].begin(), adj[i].end(), greater<int>());
    }
}

/**
 * 深度优先搜索（DFS）+ 分支限界剪枝
 */
void dfs(int u, long long current_sum, long long sum_of_visited_nodes, 
         vector<int>& current_chain, bool visited[]) {
    
    // 1. 更新全局最大值 (需要同步保护)
    if (current_sum > max_total_reward) {
        
        // 使用互斥锁保护共享资源的更新
        lock_guard<mutex> lock(best_chain_mutex);
        
        // 重新检查，防止在等待锁期间 max_total_reward 已被其他线程更新
        if (current_sum > max_total_reward) {
            max_total_reward = current_sum;
            best_chain = current_chain;
            
            // 实时输出更新
            auto times=get_elapsed_time();
            cout << "[Time: " << times << "s] ";
            cout << "发现更优链 (长度: " << best_chain.size() <<"，来自："<<current_chain[0]<< "), ";
            cout << "总和: " << max_total_reward << endl;
            
            // print best_chain
            for_each(best_chain.begin(), best_chain.end(), [](int x){ cout << x << ' '; });
            cout << endl;
            
        }
    }

    // 2. 剪枝检查（分支限界 Branch and Bound）
    long long remaining_max_sum = TOTAL_SUM - sum_of_visited_nodes;
    
    // 如果上界 U 小于或等于当前找到的最大奖励，则剪枝
    if (current_sum + remaining_max_sum <= max_total_reward) {
        return; 
    }

    // 3. 遍历当前节点 u 的所有邻居 v
    for (int v : adj[u]) {
        if (!visited[v]) {
            // 做出选择
            visited[v] = true;
            current_chain.push_back(v);
            
            // 递归探索
            dfs(v, current_sum + v, sum_of_visited_nodes + v, current_chain, visited);

            // 撤销选择（回溯）
            current_chain.pop_back();
            visited[v] = false;
        }
    }
}

/**
 * 求解主函数 (使用 OpenMP 并行化)
 */
void solve() {
    // 1. 读取 N
    cout << "请输入图的节点范围 N (1 <= N <= 100): ";
    cin >> N;
    
    if (N < 1 || N > MAX_N_LIMIT) {
        cerr << "错误: N 必须在 1 到 100 之间。" << endl;
        return;
    }
    
    // 2. 预构建图结构
    build_graph();

    // 3. OpenMP 并行化起点循环
    // 必须使用 firstprivate(N) 确保每个线程知道图的范围，尽管 N 是全局常量
    #pragma omp parallel for firstprivate(N)
    for (int start_node = 1; start_node <= N; ++start_node) {
        
        // 线程私有的状态变量
        bool thread_visited[MAX_N_LIMIT + 1];
        fill(thread_visited + 1, thread_visited + N + 1, false); // 只需清空 1 到 N
        
        vector<int> current_chain;
        long long current_sum = 0;
        long long sum_of_visited_nodes = 0;

        // 设置起点 X1
        thread_visited[start_node] = true;
        current_chain.push_back(start_node);
        current_sum = start_node;
        sum_of_visited_nodes = start_node;

        // 开始 DFS
        dfs(start_node, current_sum, sum_of_visited_nodes, current_chain, thread_visited);
    }
    
    // 4. 最终结果输出
    cout << "\n========================================" << endl;
    cout << "搜索完成。总耗时: " << get_elapsed_time() << "s" << endl;
    cout << "找到的最大总奖励 (N=" << N << ") 为: " << max_total_reward << endl;
    
    if (!best_chain.empty()) {
        cout << "对应的数字链为 (长度: " << best_chain.size() << "): " << endl;
        for (size_t i = 0; i < best_chain.size(); ++i) {
            cout << best_chain[i] << (i == best_chain.size() - 1 ? "" : ", ");
        }
        cout << endl;
    } else {
        cout << "未找到任何链。" << endl;
    }
    cout << "========================================" << endl;
}

int main() {
    // 禁用同步，加速 IO
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    solve();
    
    return 0;
}