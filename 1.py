import pulp
import time
import sys
import numpy as np

# =======================
# 1. 定义问题参数和图结构
# =======================

def solve_maximum_reward_path(N):
    """
    使用整数线性规划 (ILP) 求解 1 到 N 范围内的最大权重简单路径问题。
    """
    
    start_time = time.time()
    Nodes = range(1, N + 1)
    
    # 1.1 构建图的边集 (无向边)
    E_full = []
    for i in Nodes:
        for j in Nodes:
            if i < j and (j % i == 0 or i % j == 0):
                E_full.append((i, j))

    print(f"节点数 N: {N}")
    print(f"边数 |E|: {len(E_full)}")
    
    # 将无向边转化为双向有向边，便于建模流
    Directed_Edges = E_full + [(j, i) for i, j in E_full]
    
    # =======================
    # 2. 建立 PuLP 模型
    # =======================
    
    model = pulp.LpProblem("Maximum_Weight_Simple_Path", pulp.LpMaximize)

    # 2.1 决策变量
    y = pulp.LpVariable.dicts("NodeInPath", Nodes, cat=pulp.LpBinary)
    x = pulp.LpVariable.dicts("EdgeUsed", Directed_Edges, cat=pulp.LpBinary)
    u = pulp.LpVariable.dicts("NodeOrder", Nodes, lowBound=1, upBound=N, cat=pulp.LpInteger)
    start_i = pulp.LpVariable.dicts("IsStart", Nodes, cat=pulp.LpBinary)
    end_i = pulp.LpVariable.dicts("IsEnd", Nodes, cat=pulp.LpBinary)

    # 2.2 目标函数
    model += pulp.lpSum([i * y[i] for i in Nodes]), "Total_Reward"

    # =======================
    # 3. 约束条件 (路径和流)
    # =======================
    
    S_i = {i: [j for j in Nodes if (i, j) in Directed_Edges] for i in Nodes}
    I_i = {i: [j for j in Nodes if (j, i) in Directed_Edges] for i in Nodes}

    for i in Nodes:
        flow_out = pulp.lpSum([x[(i, j)] for j in S_i[i]])
        flow_in = pulp.lpSum([x[(j, i)] for j in I_i[i]])
        
        # 约束 1: 节点流平衡
        model += flow_out - flow_in == start_i[i] - end_i[i], f"Flow_Balance_{i}"
        
        # 约束 2: 节点包含约束
        model += flow_out <= y[i], f"Max_Flow_Out_{i}"
        model += flow_in <= y[i], f"Max_Flow_In_{i}"
        model += y[i] <= start_i[i] + end_i[i] + flow_out + flow_in, f"Node_Used_{i}"
        
        # 约束 3: 确保起点/终点必须是路径节点
        model += start_i[i] + end_i[i] <= y[i] * 2, f"End_Node_Must_Be_Used_{i}"


    # 3.3 路径端点约束
    model += pulp.lpSum([start_i[i] for i in Nodes]) == 1, "One_Start_Node"
    model += pulp.lpSum([end_i[i] for i in Nodes]) == 1, "One_End_Node"

    # 3.4 消除子回路约束 (MTZ 约束)
    M = N
    for i, j in Directed_Edges:
        # MTZ 约束：u_i - u_j + M * x_ij <= M - 1
        model += u[i] - u[j] + M * x[(i, j)] <= M - 1, f"MTZ_Simple_{i}_{j}"

    # 3.5 确保 u 变量只在路径节点上生效 
    for i in Nodes:
        # u[i] 必须 <= N * y[i] (确保 y[i]=0 时 u[i]=0)
        # 但由于 u 的下限是 1，我们需要允许 u[i]=1 即使 y[i]=0，这会导致复杂性。
        # 我们用 y[i] 自身来约束它：如果 y[i]=0，则 u[i] 必须为 0（这与 lowBound=1 冲突）
        # 解决方法：如果 y[i]=0，则流变量 x_ij 必须为 0，从而使 MTZ 约束不起作用。
        # 实际上，只要约束 2 满足，MTZ 就会主要作用于 y[i]=1 的节点。

        # 确保 u[i] >= 1 if y[i]=1
        # 这通过 u 的 lowBound=1 得到部分满足，我们添加一个强约束：
        model += u[i] >= 1 - M * (1 - y[i]), f"U_Activation_{i}"


    # =======================
    # 4. 求解
    # =======================
    
    print("\n开始求解...")
    
    # 使用 aggressive 启发式和 Cutoff (下界)
    solver = pulp.PULP_CBC_CMD(
        timeLimit=3600, 
        threads=0,
        options=[
            'feas', 
            'heur 10',
            'maxnodes 10000',
            'cutoff 3200' # 使用您的下界 3200
        ]
    )
    
    model.solve(solver)

    # 检查求解状态
    end_time = time.time()
    elapsed_time = end_time - start_time
    
    print("\n========================================")
    print(f"求解状态: {pulp.LpStatus[model.status]}")
    print(f"总耗时: {elapsed_time:.2f} 秒")
    
    # =======================
    # 5. 输出结果
    # =======================
    
    # *********** 修复点: 使用常量 LpStatusOptimal 和 LpStatusFeasible ***********
    if model.status == pulp.LpStatusOptimal or model.status == pulp.LpStatusFeasible:
        max_reward = pulp.value(model.objective)
        print(f"最大总奖励: {max_reward:.0f}")

        path_nodes = [i for i in Nodes if pulp.value(y[i]) > 0.5]
        print(f"链中包含的节点数 (长度): {len(path_nodes)}")
        
        if not path_nodes:
            print("未找到有效路径。")
            return
            
        path_dict = {}
        for i, j in Directed_Edges:
            if pulp.value(x[(i, j)]) > 0.5:
                path_dict[i] = j

        start_node_list = [i for i in Nodes if pulp.value(start_i[i]) > 0.5]
        
        if start_node_list:
             start_node = start_node_list[0]
        else:
             # 回退：如果 Start_i 未被正确识别，使用 u 变量的最小值作为起点
             u_values = {i: pulp.value(u[i]) for i in path_nodes}
             start_node = min(u_values, key=u_values.get)
        
        # 打印路径
        current = start_node
        chain = []
        visited_in_chain = set()
        
        while current in path_dict and current not in visited_in_chain:
            chain.append(current)
            visited_in_chain.add(current)
            current = path_dict[current]
        
        if current not in visited_in_chain and current in path_nodes:
             chain.append(current)

        print("\n对应的数字链:")
        print(chain)
        print(f"\n链总和验证: {sum(chain)}")

    else:
        # *********** 修复点: 使用 pulp.LpStatus[model.status] 访问状态名称 ***********
        print(f"未找到最优解或可行解。求解状态: {pulp.LpStatus[model.status]}")
        
# =======================
# 运行主函数
# =======================
if __name__ == "__main__":
    N_input = 0
    while not (1 <= N_input <= 100):
        try:
            N_input_str = input(f"请输入图的节点范围 N (1 <= N <= 100): ")
            N_input = int(N_input_str)
        except ValueError:
            print("输入无效，请重新输入。")
            N_input = 0
            
    solve_maximum_reward_path(N_input)