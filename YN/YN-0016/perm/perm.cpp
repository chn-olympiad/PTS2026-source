#include<bits/stdc++.h>
#include "perm.h"

bool subtaskA=0,subtaskB=0;
void init(int c, int t) {
    if(c==9 || c==10)subtaskA=1;
    if(c==11 || c==12)subtaskB=1;
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> ans(n);
    int l=0,r=n-1,nx=0,ny=0;
    if(!subtaskA){
        while(l<=r){
            int mid=(l+r)>>1;
            if(query(0,mid)>0){
                ny=nx=mid;
                r=mid-1;
            }else{
                l=mid+1;
            }
        }
    }
    ans[nx]=0;
    int lst=1;//last ans
    if(subtaskB){
        while(nx>0 || ny<n-1){
            if(nx>0){
                nx--;
                int res=query(nx,ny);
                if(res==lst){
                    ans[ny+1]=lst;
                    lst++;
                    nx++;
                    ny++;
                }else{
                    ans[nx]=lst;
                    lst++;
                }
            }else{
                for(;ny<n-1;ny++){
                    ans[ny+1]=lst++;
                }
            }
        }
        return ans;
    }
    int lq=0,ld=0;
    std::queue<int> q;
    std::mt19937 rd(time(0));
    while(nx>0 || ny<n-1){
        int op=-1;
        if(nx==0)op=1;
        if(ny==n-1)op=0;
        if(lq>lst)op=ld;
        if(lq==lst)op=(1^ld);
        if(op==-1){
            ld=rd()%2;
            if(ld==0)lq=query(0,ny);
            if(ld==1)lq=query(nx,n-1);
            op=(lq==lst?(!ld):ld);
        }
        if(op==0){
            int now=0;//now ans
            do{
                nx--;
                now=query(nx,ny);
                if(now==lst)q.push(nx);
            }while(nx>0 && now==lst);
            ans[nx]=lst;
            for(int i=lst+1;i<now;i++){
                ans[q.front()]=i;
                q.pop();
            }
            lst=now;
        }else{
            int now=0;//now ans
            do{
                ny++;
                now=query(nx,ny);
                if(now==lst)q.push(ny);
            }while(ny<n-1 && now==lst);
            ans[ny]=lst;
            for(int i=lst+1;i<now;i++){
                ans[q.front()]=i;
                q.pop();
            }
            lst=now;
        }
    }
    return ans;
}
