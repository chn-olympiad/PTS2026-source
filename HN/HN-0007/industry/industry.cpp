#include<bits/stdc++.h>
using namespace std;
int testid;
int n,q;
vector<int> ljb[100005];
int rnk[100005];
int need[100005];
vector<int> D[100005];
int dep[100005];
int father[100005];
vector<int> son[100005];
int mdep[100005];
bool cmp(int a,int b){return a>b;}
void getD(int cur,int fa){
   father[cur]=fa;
   mdep[cur]=1;
   dep[cur]=dep[fa]+1;
   for(int v:ljb[cur]){
      if(v==fa)continue;
      getD(v,cur);
      mdep[cur]=max(mdep[v]+1,mdep[cur]);
   }
   D[mdep[cur]].push_back(cur);
   return;
}
int meta=0;
bool cmpv(vector<int> &A,vector<int> &B){//A<B返回true
   // cerr<<++meta<<'\n';
   // cerr<<A.size()<<' '<<B.size()<<'\n';
   for(int i=0;i<A.size();i++){
      if(i>=B.size())return false;
      // assert(i<A.size()&&i<B.size());
      if(A[i]<B[i])return true;
      if(A[i]>B[i])return false;
   }
   if(A.size()==B.size())return false;
   return true;
}
bool cmpvv(int x,int y){
   // printf("x=%d y=%d\n",x,y);
   return cmpv(son[x],son[y]);
}
bool geteq(vector<int> &A,vector<int> &B){
   if(A.size()^B.size())return false;
   for(int i=0;i<A.size();i++)if(A[i]^B[i])return false;
   return true;
}
void solve(int x){
   for(int i=1;i<=n;i++)D[i].clear(),son[i].clear();
   getD(x,0);
   int pre=0;
   
   for(int i=1;i<=n;i++){
      // printf("i=%d\n",i);
      if(!D[i].size())continue;
      for(int v:D[i]){
         for(int V:ljb[v]){
            if(V==father[v])continue;
            son[v].push_back(rnk[V]);
         }
         sort(son[v].begin(),son[v].end(),cmp);
      }
      // for(int v:D[i]){
      //    printf("%d ",v);
      //    // assert(v>0);
      // }
      // puts("");
      // if(i==1)exit(0);
      sort(D[i].begin(),D[i].end(),cmpvv);
      // exit(0);
      int less=0;//less表示有多少个点小于我
      int eqless=0;//eqless表示有多少个点小于等于我
      for(int j=0;j<D[i].size();j++){
         while(less<j&&!geteq(son[D[i][j]],son[D[i][less]]))less++;
         eqless=less;
         while(eqless<D[i].size()&&(geteq(son[D[i][eqless]],son[D[i][j]])))eqless++;
         rnk[D[i][j]]=pre+less;
         need[D[i][j]]=n-(pre+eqless)+1;
         // if(D[i][j]==2)printf("pre=%d eqless=%d\n",pre,eqless);
      }
      less=D[i].size()-1;//
      // for(int j=D[i].size()-1;j>=0;j--){
      //    need[D[i][j]]=n-pre-less;
      // }
      pre+=D[i].size();
   }
   return;
}

int heavy[100005];
int siz[100005];
int top[100005];
int F[100005];
int tot;
int dfn[100005];
void getheavy(int cur,int fa){
   siz[cur]=1;
   F[cur]=fa;
   for(int v:ljb[cur]){
      if(v==fa)continue;
      getheavy(v,cur);
      siz[cur]+=siz[v];
      if(siz[v]>siz[heavy[cur]])heavy[cur]=v;
   }
   return;
}
void gettop(int cur,int fa,int Top){
   dfn[cur]=++tot;
   top[cur]=Top;
   if(heavy[cur]){
      gettop(heavy[cur],cur,Top);
   }
   for(int v:ljb[cur]){
      if(v==fa)continue;
      if(v==heavy[cur])continue;
      gettop(v,cur,v);
   }
   return;
}
int getdis(int x,int y){
   int len=0;
   while(top[x]^top[y]){
      if(dfn[x]<dfn[y])swap(x,y);
      len+=dfn[x]-dfn[top[x]]+1;
      x=F[top[x]];
   }
   len+=abs(dfn[x]-dfn[y]);
   return len;
}

int main(){
   freopen("industry.in","r",stdin);
   freopen("industry.out","w",stdout);
   scanf("%d",&testid);
   scanf("%d",&n);
   for(int i=1;i<n;i++){
      int u,v;
      scanf("%d%d",&u,&v);
      ljb[u].push_back(v);
      ljb[v].push_back(u);
   }
   getheavy(1,0);
   gettop(1,0,1);
   int mid=0;
   for(int i=1;i<=n;i++){
      if(ljb[i].size()==n-1){
         mid=i;
      }
   }
   scanf("%d",&q);
   int calc=0;
   while(q--){
      int s,t,o1,o2,r;
      scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
      if(mid){
         vector<int> S;
         vector<int> T;
         if(!o1)S.push_back(s);
         else{
            S.push_back(s);
            if(s^t){
               S.push_back(t);
               if((s^mid)&&(t^mid)){
                  S.push_back(mid);
               }
            }
         }
         if(!o2)T.push_back(t);
         else{
            T.push_back(t);
            if(s^t){
               T.push_back(s);
               if((s^mid)&&(t^mid)){
                  T.push_back(mid);
               }
            }
         }
         int sum=0;
         for(int s:S){
            for(int t:T){
               int rnk=0;
               if(s==mid){
                  if(t==mid)rnk=1;
                  else rnk=2;
               }
               else{
                  if(s==t)rnk=1;
                  else if(t==mid)rnk=2;
                  else rnk=3;
               }
               if(rnk<=r){
                  sum++;
               }
            }
         }
         printf("%d\n",sum);
         continue;
      }
      if(r==1){
         if(s==t){
            puts("1");
            continue;
         }
         if(o1^o2){
            puts("1");
            continue;
         }
         if(!o1){
            puts("0");
            continue;
         }
         printf("%d\n",getdis(s,t)+1);
         continue;
      }
      // if(++calc<9903)continue;
      solve(s);
      // printf("%d %d\n",o1,o2);
      // printf("s=%d t=%d r=%d\n",s,t,r);
      // for(int i=1;i<=n;i++){
      //    printf("i=%d need=%d rnk=%d\n",i,need[i],rnk[i]);
      // }
      // puts("");
      printf("%d\n",(need[t]<=r));
      // return 0;
   }
   return 0;
}
/*
考虑怎么直接比较两个节点的字典序

显然如果每个子树都一样那后面也不用比了

对于一个子树，我用集合的方式表达之后，接下来就只需要集合比大小了

也就是说重要的是子树排名才对。

考虑每个点都直接放dep算了，如果一个点只有一个儿子，可以直接缩，否则的话考虑把dep做成集合

现在最重要的事是对于每个点做出儿子的子树排名，做出来了之后考虑就可以O(n)比较一次字典序？

肯定还是先比maxdep，然后去chk子树？

考虑自底向上逐层合并
考虑rnk统计的是有多少个人比他小，
*/