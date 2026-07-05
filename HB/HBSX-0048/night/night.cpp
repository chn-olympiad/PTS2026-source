#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename T>
void read(T &x){
    x=0;
    char c=getchar();bool f=0;
    while(c>'9'||c<'0'){if(c=='-'){f=1;}c=getchar();}
    while(c<='9'&&c>='0'){x=(x<<3)+(x<<1)+c-48;c=getchar();}
    if(f){x=-x;}return ;
}
const int N = 1e3+10;
int a[N],b[N];
deque<int>q;
int n,m;
bool solve(int x,int l){
    q.clear();
    int f1,f2;
    for(int i=1;i<=n;i++){q.push_back(a[i]);}
    for(int i=1;i<=l;i++){
        if(x&1){
            f1=q.front();q.pop_front();f2=q.front();q.pop_front();
            q.push_back(f1^f2);
        }
        else{
            f1=q.back();q.pop_back();f2=q.back();q.pop_back();
            q.push_front(f1^f2);
        }
        x>>=1;
    }
    l=q.size();
    for(int i=0;i<l;i++){
        if(q[i]!=b[i+1]){return false;}
    }return true;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    // freopen("input.txt","r",stdin);
    // freopen("1.out","w",stdout);
    int c,t;
    read(c);read(t);
    while(t--){
        read(n);read(m);
        for(int i=1;i<=n;i++){
            read(a[i]);
        }
        for(int i=1;i<=m;i++){
            read(b[i]);
        }
        if(c>=3){
            int x=0;
            for(int i=1;i<=n;i++){
                x^=a[i];
            }
            int y=0;
            for(int i=1;i<=m;i++){
                y^=b[i];
            }
            if(x==y){
                puts("Yes");
                for(int i=1;i<=n-m;i++){
                    putchar('1');putchar(' ');
                }puts("");
            }else{
                puts("No");
            }
        }else{
            bool f=0;
            for(int i=0;i<(1<<(n-m));i++){
                if(solve(i,n-m)){
                    f=1;
                    puts("Yes");
                    int x=i;
                    for(int j=0;j<(n-m);j++){
                        if(x&1){putchar('1');putchar(' ');}
                        else {putchar('2');putchar(' ');}
                        x>>=1;
                    }puts("");
                    break;
                }
            }
            if(!f){puts("No");}
        }
    }
    
    return 0;
}