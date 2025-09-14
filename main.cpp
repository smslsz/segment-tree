#include <iostream>

#define N 500005
#define lc p<<1     //相等于乘二
#define rc p<<1|1   //相当于乘二加一
using namespace std;

int w[N];
//我们先建立一个结构体node，用于表示树里面的节点
struct node {
    int l, r, sum;//分别是左区间、右区间、和区间之和（未必一定是区间之和，可以抽象为一种性质）
}tr[N*4]; //建立一个有4N个节点的树

//然后我们递归建树，自顶向下
void build(int p,int l,int r) {  //p是节点的编号
    tr[p]={l, r, w[l]};//这个w[l]即为第l个数据的值，在此处不会被计算，直到递归到叶子节点的时候才会开始使用
    if(l==r)return; //如果是叶子节点，直接返回
    int mid=l+r>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);//递归为子节点
    tr[p].sum=tr[lc].sum+tr[rc].sum; //在递归后面的东西在回溯时处理，回溯自底向上把每个区间和更新
}

//点修改函数:从根节点进，递归找到要跟新的叶子节点，然后从下往上更新每个节点的sum的值
void update(int p,int x,int k) { //x为要修改的节点，k为修改量，总是从根节点进入所以调用时p=1
    if(tr[p].l==x && tr[p].r==x) {
        tr[p].sum += k;
        return; //若找到叶子节点，修改值后return
    }
    int mid=tr[p].l+tr[p].r>>1;
    if(x<=mid) {update(lc, x, k);}
    if(x>mid) {update(rc, x, k);}
    tr[p].sum=tr[lc].sum+tr[rc].sum;
}
//区间查询：从根节点进；若查询区间完全覆盖当前区间，直接返回sum；若左子节点与查询区间有重叠，递归访问左子树；右侧同理
int query(int p, int x, int y){
    if(x<=tr[p].l && y>=tr[p].r) return tr[p].sum;//覆盖则返回
    int mid=tr[p].l+tr[p].r>>1;
    int sum=0;
    if(x<=mid) sum+=query(lc,x,y);
    if(y>=mid+1) sum+=query(rc,x,y);
    return sum;
}
int main() {
    int w[N];
    return 0;
}

//这是不带懒标记的版本，加上lazy_tag以后可以做到区间修改也在logn