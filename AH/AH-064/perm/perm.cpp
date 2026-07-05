#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C,vis[30005];
int mp[105][105];
vector<int>db;
int vis2[15];
void init(int c,int t){
        C=c;
        return ;
}
bool dfs(int i,int n){
	if(i>=n){
		bool p=1;
		for(int i=0;i<n;i++){
			memset(vis2,0,sizeof(vis2));
			int num=0;
			for(int j=i;j<n;j++){
				vis2[db[j]]=1;
				while(vis2[num])num++;
				if(num!=mp[i][j]){
					p=0;
					break;
				}
			}
			if(!p)break;	
		}
		if(!p)return 0;
		else return 1;
	}
	for(int k=0;k<n;k++){
		if(vis[k])continue;
		else{
			vis[k]=1; db.push_back(k);
			if(dfs(i+1,n))return 1;		
			vis[k]=0; db.pop_back();
		}
	}
	return 0;
}
vector<int>perm(int n){
        vector<int>d,d2,d3;
        memset(vis,0,sizeof(vis));
        if(C>=9&&C<=10){
                d.push_back(0);
                for(int k=n-2;k>=1;k--){
                        int q=query(0,k);
                        while(vis[q])q++;
                        vis[q]=1;
                        d2.push_back(q);
                }
                for(int i=1;i<n;i++)if(!vis[i]){
                        d2.push_back(i);
                        break;
                }
                for(int i=d2.size()-1;i>=0;i--)d.push_back(d2[i]);
        }else if(C>=11&&C<=12){
                int lft=0,rgt=n-1;
                int lcn=query(lft+1,rgt),rcn=query(lft,rgt-1);
                int cnt=n;
                while(lft<rgt){
                        if(lcn<rcn){
                                d3.push_back(--cnt),rgt--;
                                if(rgt>lft)rcn=query(lft,rgt-1);
                        }else{
                                d2.push_back(--cnt),lft++;
                                if(lft<rgt)lcn=query(lft+1,rgt);
                        }
                }
                for(int v1 : d2)d.push_back(v1);
                d.push_back(0);
                for(int i=d3.size()-1;i>=0;i--)d.push_back(d3[i]);
        }else if(C>=1&&C<=3){
		memset(mp,0,sizeof(mp));
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				mp[i][j]=query(i,j);	
			}
		}
		dfs(0,n);
		for(int v : db)d.push_back(v);
	}
        return d;
}

