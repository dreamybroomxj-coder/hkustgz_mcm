#include <vector>
#include <algorithm>
using namespace std;
vector<vector<int>> a;
vector<int> b;
typedef vector<int,int> sol_element;
struct solution{
    int sum;
    vector<sol_element> path;
};

int main(){
    for (int i =1;i<100;i++){
        for (int j=0;j<(int)(100/(i));j++)   b.push_back(j*i);
        for (int j=0;j<i;j++){
            if (i%j==0) b.push_back(j);
        }
        a.push_back(b);
        b.clear();
    }
    //完成路径图

    return 0;
}
