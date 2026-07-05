#include<cstring>
#include "perm.h"


using namespace std;
const int M = 3e4 + 10;
bool vis[M];
int C,T;
void init(int c, int t) {
    C = c,T = t;
    return;
}

int find_0(int n){
    int l=0,r = n-1;
    while(l<r){
        int mid = (l+r)>>1;
        int x = query(l,mid);
        if(x==0)l = mid+1;
        else r = mid;
    }
    return l;
}

std::vector<int> solva_9_10(int n){
    memset(vis,0,sizeof vis);
    std::vector<int> ve(n);
    ve[n-1] = query(0,n-2);
    vis[ve[n-1]] = 1;

    for(int i=n-2;i>0;i--){
        int x = query(0,i-1);
        if(x!=ve[i+1]) vis[ve[i] = x] = 1;
        else{
            int l = 0;
            for(int j=0;j<=i;j++){
                while(vis[l])l++;
                ve[j] = l++;
            }
            break;
        }
    }
    return ve;
}
std::vector<int> solva_11_12(int n){
    std::vector<int> ve(n);
    int cnt = 1;
    ve[0] = query(1,n-1);
    int r = n-1;
    for(int i=n-1;i>ve[0];i--) ve[r--] = i,cnt++;
    for(int i=2;i<n&&cnt<n;i++){
        int x = query(i,n-1);
        ve[i-1] = x;
        cnt++;
        for(int j=ve[i-2]-1;j>ve[i-1]&&cnt<n;j--) ve[r--] = j,cnt++;
    }
    return ve;
}

std::vector<int> perm(int n) {
    if(C==11||C==12){
        return solva_11_12(n);
    }else if(C==9||C==10){
        return solva_9_10(n);
    }
    //----------------------
    memset(vis,0,sizeof vis);
    std::vector<int> ve(n);
    for(int i=0;i<n;i++) ve[i] = -1;
    vis[ve[n-1] = query(0,n-2)] = 1;
    vis[ve[0]   = query(1,n-1)] = 1;
    int l=1,r=n-2;
    for(int i=r;i>=l;i--){
        int x = query(0,i-1);
        r = i;
        if(x!=ve[i+1]) vis[ve[i] = x] = 1;
        else break;
    }
    for(int i=l;i<=r;i++){
        int x = query(i+1,n-1);
        l = i;
        if(x!=ve[i-1]) vis[ve[i] = x] = 1;
        else break;
    }
    int temp = find_0(n);
    ve[temp] = 0;
    vis[0] = 1;
    int q1 = query(0,temp),q2 = query(temp,n-1);

    int k=1;

    if(q1!=1){
        int last = 1;
        int h = temp-1;
        while(h>=l){
            int now = query(h,temp);
            if(now!=last){
                vis[ve[h] = k] = 1;
                k++;
                if(now-last>1){
                    for(int i=h+1;i<temp;i++){
                        if(ve[i]!=-1)continue;
                        while(vis[k]&&k<now) k++;
                        if(k>=now)break;
                        vis[ve[i] = k] = 1;
                        k++;
                    }
                    break;
                }
                last = now;
            }
            h--;
        }
    }else{
        int last = 1;
        int h = temp+1;
        while(h<=r){
            int now = query(temp,h);
            if(now!=last){
                vis[ve[h] = k] = 1;
                k++;
                if(now-last>1){
                    for(int i=temp+1;i<h;i++){
                        if(ve[i]!=-1)continue;
                        while(vis[k]&&k<now) k++;
                        if(k>=now)break;
                        vis[ve[i] = k] = 1;
                        k++;
                    }
                    break;
                }
                last = now;
            }
            h++;
        }
    }

    if(!vis[q1]){
        vis[q1] = 1;
        ve[temp+1] = q1;
    }
    if(!vis[q2]){
        vis[q2] = 1;
        ve[temp-1] = q2;
    }
    k = 1;

    k = 1;
    for(int i=l;i<temp;i++){
        if(ve[i]!=-1) continue;
        while(vis[k]&&k<q1)k++;
        if(k>=q1)break;
        vis[ve[i] = k] = 1;
        k++;
    }
    k = 1;
    for(int i=temp+1;i<=r;i++){
        if(ve[i]!=-1) continue;
        while(vis[k]&&k<q2)k++;
        if(k>=q2)break;
        vis[ve[i] = k] = 1;
        k++;
    }
    k = 1;
    for(int i=l;i<=r;i++){
        if(ve[i]!=-1) continue;
        while(vis[k])k++;
        vis[ve[i] = k] = 1;
        k++;
    }
    return ve;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
