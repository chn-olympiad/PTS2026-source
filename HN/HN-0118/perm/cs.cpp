#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}
namespace ha{
int a[N],f[N],vis[N],y,mid;
void init(int c, int t) {
    return;
}
int find(int x){
    if(f[x]==x) return x;
    return f[x]=find(f[x]);
}
void del(int pos,int val){
    f[pos]=find(pos+1);
    a[pos]=val;
    vis[val]=pos;
}
std::vector<int> perm(int n) {
    for(int i=0;i<=n;i++){
        f[i]=i;
        vis[i]=-1;
    }
    y=-1;
    for(int i=n-2;i>=0;i--){
        int x=query(0,i);
        if(x!=y){
            del(i+1,x);
            y=x;
        }
        mid=i+1;
        if(x==0) break;
    }

    y=-1;
    for(int i=1;i<=mid;i++){
        int x=query(i,n-1);
        if(x!=y){
            del(i-1,x);
            y=x;
        }
    }
    int l=mid,r=mid;
    for(int i=1;i<n;i++){
        if(vis[i]!=-1){
            if(vis[i]<l) l=vis[i];
            if(vis[i]>r) r=vis[i];
        }
        else{
            del(find(l),i);
        }
    }

    vector<int>c;
    for(int i=0;i<n;i++)
        c.push_back(a[i]);
    return c;
}
}   

using namespace ha;

signed main() {
    freopen("perm1.in","r",stdin);
    freopen("perm.out","w",stdout);
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {

        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        // for(auto x:q) cout<<x<<' ';cout<<'\n';
        if (static_cast<int>(q.size()) != n) {

            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout<< "Wrong answer." << std::endl;
                    return 0;
                }
            }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}