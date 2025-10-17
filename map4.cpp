#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <map>
#include <omp.h> // 引入 OpenMP 头文件
#include <mutex> // C++ 标准库中的互斥锁，用于保护 best_chain

using namespace std;

// 最大节点数
const int MAX_N = 100;

// 图的邻接表表示 (1-based indexing)
vector<int> adj[MAX_N + 1];

// 记录当前数字是否已被使用 (需要在每个线程内部独立维护)
// 注意：visited数组现在必须是局部或动态分配，但为了简化OpenMP，
// 我们在循环内创建/清空，这对于每个线程来说就是私有的。

// 存储找到的最大总和 (共享变量，需要原子操作或互斥锁)
// 使用 volatile 提示编译器该变量可能被外部修改
volatile long long max_total_reward = 0; 

// 存储最大总和对应的数字链 (共享变量，需要互斥锁保护)
vector<int> best_chain;
mutex best_chain_mutex; // 互斥锁，用于保护 max_total_reward 和 best_chain


const long long TOTAL_SUM_1_TO_100 = 4000;
//用于剪枝的判断
//肯定不可能搞到5050，我们或许可以估算一下结果的上界，把5050换成这个上界，这样剪枝可以更紧

void build_graph() {
    //预处理：构建图的邻接表 (与单线程版本相同)
    for (int i = 1; i <= MAX_N; ++i) {
        for (int j = i + 1; j <= MAX_N; ++j) {
            if (j % i == 0) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }
    // 启发式优化：降序排列
    for (int i = 1; i <= MAX_N; ++i) {
        sort(adj[i].begin(), adj[i].end(), greater<int>());
    }
}

/**
 * 深度优先搜索（DFS）+ 分支限界剪枝
 * @param u 当前节点（数字）
 * @param current_sum 当前链的总和
 * @param sum_of_visited_nodes 当前链中所有节点的总和
 * @param current_chain 当前的数字链
 * @param visited 线程私有的 visited 数组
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
            // 实时输出是可选的，但会引入额外的I/O竞争
            // cout << "Find better chain (Len: " << best_chain.size() << ") sum " << max_total_reward << endl;
        }
    }

    // 2. 剪枝检查（使用共享的 max_total_reward）
    // Sum_Unvisited = TOTAL_SUM_1_TO_100 - sum_of_visited_nodes
    long long remaining_max_sum = TOTAL_SUM_1_TO_100 - sum_of_visited_nodes;
    
    // 如果上界 U 小于或等于当前找到的最大奖励，则剪枝
    // 这里读取 max_total_reward，尽管它是一个 volatile 共享变量，但读操作是安全的。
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
    // 1. 预构建图结构 (只需执行一次)
    build_graph();

    // 2. OpenMP 并行化起点循环
    // #pragma omp parallel for 指示编译器并行执行 for 循环
    // private(visited, current_chain, current_sum, sum_of_visited_nodes) 
    // 确保每个线程有自己的局部变量副本，避免数据竞争
    #pragma omp parallel for
    for (int start_node = 1; start_node <= MAX_N; ++start_node) {
        
        // 线程私有的状态变量
        // 动态分配或使用局部数组，以确保每个线程拥有独立的 visited 状态
        bool thread_visited[MAX_N + 1];
        fill(thread_visited + 1, thread_visited + MAX_N + 1, false);
        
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
    
    // 3. 输出结果
    cout << "最大总奖励为: " << max_total_reward << endl;
    
    // 在主线程中安全地访问最终结果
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