#include<bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
#define raed read
#define Spa putchar(' ')
#define Nxt puts("")
#define Pline puts("---------------------");
namespace FastIO{
    int read_x,read_f,write_top;
    char read_char;
    int write_st[20];
    int read(int &x){
        x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            x=(x<<1)+(x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return x=x*read_f;
    }
    int read(){
        read_x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            read_x=(read_x<<1)+(read_x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return read_x*read_f;
    }
    void write(int x){
        if(x<0)putchar('-'),x=-x;
        do{
            write_st[++write_top]=x%10;
            x/=10;
        }while(x);
        while(write_top)putchar(write_st[write_top--]+'0');
    }
    void tomax(int &x,int y){
        if(x<y)x=y;
        return ;
    }
    void tomin(int &x,int y){
        if(x>y)x=y;
        return ;
    }
}
using namespace FastIO;
using namespace std;
const int N=3e4+5;
int pos[N];
set<int>st;
map<pii,int>vis;
void init(int type,int t){
    
}
int getquery(int l,int r){
    if(l>r)swap(l,r);
    if(vis.count({l,r}))return vis[{l,r}];
    return vis[{l,r}]=query(l,r);
}
int get_zero(int n){
    int l=0,r=n-1,res=-1;
    while(l<=r){
        int mid=l+r>>1;
        if(getquery(0,mid)!=0){
            res=mid;
            r=mid-1;
        }else l=mid+1;
    }
    return res;
}
vector<int> perm(int n){
    for(int i=0;i<n;i++)st.insert(i);
    vis.clear();
    pos[0]=get_zero(n);
    st.erase(pos[0]);
    if(query(0,pos[0])!=1){
        //说明 pos[1]\in [0,pos[0]-1]
        pos[1]=0;
        int l=0,r=pos[0]-1;
        while(l<=r){
            int mid=l+r>>1;
            if(getquery(mid,pos[0])!=1){
                pos[1]=mid;
                l=mid+1;
            }else r=mid-1;
        }
    }else{
        pos[1]=n-1;
        int l=pos[0]+1,r=n-1;
        while(l<=r){
            int mid=l+r>>1;
            if(getquery(mid,pos[0])!=1){
                pos[1]=mid;
                r=mid-1;
            }else l=mid+1;
        }
    }
    
    st.erase(pos[1]);
    // write(pos[0]),Spa,write(pos[1]),Nxt;
    for(int i=2,L=min(pos[0],pos[1]),R=max(pos[0],pos[1]);i<n;i++){
        if(getquery(L,R)!=i){
            // if(i==3)write(L),Spa,write(R),Nxt;
            auto it=st.lower_bound(L);
            pos[i]=*it;
            // if(i==2)Pline;
            // if(i==3)write(pos[i]),Nxt;
            st.erase(it);
            continue;
        }
        if(getquery(0,R)!=i){
            //在 [0,L-1] 之中 
            int l=0,r=L-1;
            while(l<=r){
                int mid=l+r>>1;
                if(getquery(mid,R)!=i){
                    pos[i]=mid;
                    l=mid+1;
                }else r=mid-1;
            }
        }else{
            // if(i==3)Pline;
            //在 [R+1,n-1] 之中 
            int l=R+1,r=n-1;
            // write(getquery(L,6)),Nxt;
            while(l<=r){
                int mid=l+r>>1;
                if(getquery(L,mid)!=i){
                    pos[i]=mid;
                    r=mid-1;
                }else l=mid+1;
            }
        }
        // if(i==2)write(pos[i]),Nxt;
        st.erase(pos[i]);
        tomin(L,pos[i]),tomax(R,pos[i]);
        // if(i==2)cout<<L<<' '<<R<<endl;
        // if(i==2){
        //     for(int x:st)write(x),Spa;
        //     Nxt;
        // }
    }
    vector<int>res=vector<int>(n);
    for(int i=0;i<n;i++)
        res[pos[i]]=i;
    // for(int i=0;i<n;i++)
    //     cout<<res[i]<<' ';
    // cout<<endl;
    return res;
}
/*
0 1
4
2 0 1 3 
得到 0 的位置之后，不难想利用 0 的位置，可以在 log n 次询问内找到 1 的位置 
现在的问题是怎么求出 2 的位置？
如果在 0,1 中间，该怎么求出 2 的位置？
不妨让 pos_0<pos_1
那么我们宣称，在 [pos_0+1,pos_1-1] 的任意一个位置，都可以是 2
为什么呢？
不妨分类讨论 
如果 query(l,r)
l<=pos_0,r>=pos_1，那么 query(l,r)=3
l>pos_0,r>=pos_1，那么 query(l,r)=0
l<=pos_0,r<pos_1，那么 query(l,r)=1
l>pos_0,r<pos_1，那么 query(l,r)=0
跟 2 在哪里没有关系 
假设我们现在已经求出了 [0,i-1] 的位置，要求出 i 的位置 
查询 [0,i-1] 中最左边的位置 L，最右边的位置 R
查询 query(L,R) 如果 != i，那么说明 i 在 [L,R] 中间，随便找一个空位放入即可 
*/