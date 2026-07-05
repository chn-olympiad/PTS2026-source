#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    int a[509][509];
    int h[509];
    std::vector<std::vector<int>> q;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            a[i][j]=0;
        }
        h[i]=0;
    }
    for(int i=0;i<m;++i){
        a[u[i]][v[i]]=1;
        a[v[i]][u[i]]=1;
        h[u[i]]++;
        h[v[i]]++;
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<n;++i){
            for(int j=i+1;j<=n;++j){
                std::vector<int> qq;
                if(a[i][j]==0){
                    qq.push_back(i);
                    qq.push_back(j);
                    invert(qq);
                }
            }
        }
    }
    else if(k==3){
        int len=0;
        for(int i=1;i<=n;++i){
            if(h[i]>=n-2) continue;
            int x=1,y=n;
            while(h[i]<n-2){
                while(1){
                    if(x!=i && a[x][i]==0) break;
                    x++;
                }
                while(1){
                    if(y!=i && a[y][i]==0) break;
                    y--;
                }
                h[i]+=2;
                h[x]++;
                h[y]++;
                a[x][i]=1;
                a[i][x]=1;
                a[y][i]=1;
                a[i][y]=1;
                if(a[x][y]){
                    h[x]--;
                    h[y]--;
                    a[x][y]=0;
                    a[y][x]=0;
                }
                else{
                    h[x]++;
                    h[y]++;
                    a[x][y]=1;
                    a[y][x]=1;
                }
                std::vector<int> qq;
                qq.push_back(i);
                qq.push_back(x);
                qq.push_back(y);
                q.push_back(qq);
                len++;
            }
        }
        int sum=0;
        for(int i=1;i<=n;++i){
            sum+=h[i];
        }
        sum/=2;
        report(sum);
        for(int i=0;i<len;++i){
            invert(q[i]);
        }
    }
    else{
        int sum=0;
        for(int i=1;i<=n;++i){
            while(1){
                if(h[i]>n-1){
                    h[i]=h[i]-2;
                    break;
                }
                h[i]=h[i]+2;
            }
            sum+=h[i];
        }
        report(sum/2);
    }
   /* report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});*/
}
