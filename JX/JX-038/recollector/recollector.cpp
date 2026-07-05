#include<bits/stdc++.h>
using namespace std;
long long p=998244353;
struct TN{
    vector<int> nodes;
    int parent;
    int cs=0;
    long long hc2=-1;
    long long hc3=-1;
};

long long ksm(int a,int n){
    long long s=a;
    long long r=1;
    while(n>0){
        if(n&1){
            r=(r*s)%p;
        }
        s=(s*s)%p;
        n=n>>1;
    }
    return (r%p);
}

int c,t,n;
TN tree[5050];

void addCS(int nd){
    if(tree[nd].nodes.size()==0){
        tree[nd].cs=1;
        int ycs=1;
        while(tree[nd].parent!=0){
            nd=tree[nd].parent;
            if(tree[nd].cs<=ycs+1){
                tree[nd].cs=ycs+1;
                ycs=ycs+1;
            }else{
                break;
            }
        }
    }
}

long long solve(int nd){
    if(tree[nd].hc3!=-1) return tree[nd].hc3;
    if(tree[nd].parent>0){
        return (tree[nd].hc2+solve(tree[nd].parent))%p;
    }
    tree[nd].hc3=0;
    return 0;
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n;
        if(n==1){
            cout << 0 << endl;
            continue;
        }
        memset(tree,0,sizeof(tree));
        for(int i=0;i<n-1;i++){
            int a,b;cin>>a>>b;
            // cout << a <<" " << b <<endl;
            if(a>b){
                int tb=b;
                b=a;a=tb;
            }
            addCS(a);
            tree[a].nodes.push_back(b);
            tree[b].parent=a;
         }
        for(int i=1;i<=n;i++){
            tree[i].hc3=-1;
            if(tree[i].nodes.size()>0){
                int si=tree[i].nodes.size();
                int total=0;
                for(int j=0;j<si;j++){
                    total+=tree[tree[i].nodes[j]].cs+1;
                }
                for(int j=0;j<si;j++){
                    int bi=tree[i].nodes[j];
                    // tree[bi].hc=((tree[bi].cs+1)*ksm(total,p-2))%p;
                    tree[bi].hc2=((total-(tree[bi].cs+1))*ksm(total,p-2))%p;
                }
            }
            // cout <<i<<" "<< tree[i].parent << " " << tree[i].cs << endl;
        }
        long long r=0;
        for(int i=2;i<=n;i++){
            long long ri=solve(i);
            // cout << i << ":" << ri << endl;
            r+=ri; 
            r=r%p;
        }
        cout << r << endl;
    }
    // long long yd=99824441;
    // cout << (yd*20%p);
    return 0;
}