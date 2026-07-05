#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int Nbf=19;
int rn,rc,rtt,qry[Nbf][Nbf],p[Nbf],q[Nbf],s[Nbf];
void init(int c,int t){
	rc=c,rtt=t;
}
bool checker(int l,int r){
	for(int i=0;i<=rn;i++) s[i]=0;
	for(int i=l;i<=r;i++) s[q[i]]++;
	int res=-1;
	for(int i=0;i<=rn;i++) if(s[i]==0){res=i; break;}
	if(res==qry[l][r]) return true;
	return false;
}
vector<int> solveBF(){
	for(int l=0;l<rn;l++)
		for(int r=l;r<rn;r++)
			qry[l][r]=query(l,r);
	for(int i=0;i<rn;i++) p[i]=i;
	do{
		for(int i=0;i<rn;i++) q[i]=p[i];
		bool rflag=true;
		for(int l=0;l<rn;l++) if(rflag)
			for(int r=l;r<rn;r++)
				if(checker(l,r)==false){
					rflag=false; break;
				}
		if(rflag==true) break;
	}while(next_permutation(p,p+rn));
	vector<int> ans(rn);
	for(int i=0;i<rn;i++) ans[i]=q[i];
	return ans;
}
const int N=30009;
int qrA[N],nxt[N],pre[N];
vector<int> solveA(){
	for(int r=0;r<rn;r++) nxt[r]=r+1;
	for(int r=1;r<rn;r++) pre[r]=r-1;
	for(int r=0;r<rn;r++) qrA[r]=query(0,r);
	vector<int> ans(rn);
//	for(int r=0;r<rn;r++) ans[r]=qrA[r];
//	return ans;
	for(int i=0;i<rn;i++) ans[i]=-1;
	ans[0]=0;
	int nwcnt=1;
	for(int r=1;r<rn;r++){
		if(qrA[r]!=qrA[r-1]){
			ans[r]=nwcnt; nwcnt++;
			nxt[pre[r]]=nxt[r]; pre[nxt[r]]=pre[r];
			while(nwcnt<qrA[r]){
				ans[nxt[0]]=nwcnt; nwcnt++;
				int v=nxt[0];
				nxt[pre[v]]=nxt[v]; pre[nxt[v]]=pre[v];
			}
		}
	}
	for(int i=0;i<rn;i++) if(ans[i]==-1) ans[i]=nwcnt,nwcnt++;
	return ans;
}
int isB[N];
vector<int> solveB(){
	vector<int> ans(rn);
	for(int i=0;i<rn;i++) ans[i]=-1,isB[i]=0;
	int id=-1;
	for(int i=0;i<rn;i++){
		int qr=query(0,i);
		if(qr!=0){id=i; break;}
	}
	ans[id]=0; isB[0]=1;
	for(int i=id+1;i<rn;i++) ans[i]=query(0,i-1),isB[ans[i]]=1;
	for(int i=0;i<rn;i++)
		if(isB[i]==0) ans[--id]=i;
	return ans;
}
int ql[N],qr[N],nxtn[N],pren[N],isn[N];
int lf[N],lfcnt,rt[N],rtcnt;
vector<int> tol[N],tor[N];
vector<int> solvenplog(){
	vector<int> ans(rn);
	int nwcnt=1;
	for(int i=0;i<rn;i++) ans[i]=-1,ql[i]=qr[i]=-1,isn[i]=0,tol[i].clear(),tor[i].clear();
	ql[rn-1]=qr[0]=rn;
	int l=0,r=rn-1,mid=0,id=rn-1;
	for(int i=rn-2;i>=0;i--){
		ql[i]=query(0,i);
		if(ql[i]==0){id=i+1; break;}
	}
	ans[id]=0; isn[0]=1;
	int cnt=ql[id];
	for(int i=id+1;i<rn;i++){
		if(ql[i]==-1) ql[i]=query(0,i);
		if(ql[i]!=ql[i-1]){
			ans[i]=cnt; isn[cnt]=1; 
			for(int j=cnt+1;j<ql[i];j++) tol[i].push_back(j);
			cnt=ql[i];
		}
	}
	qr[id]=query(id,rn-1);
	cnt=qr[id];
	for(int i=id-1;i>=0;i--){
		if(qr[i]==-1) qr[i]=query(i,rn-1);
		if(qr[i]!=qr[i+1]){
			ans[i]=cnt; isn[cnt]=1;
			for(int j=cnt+1;j<qr[i];j++) tor[i].push_back(j);
			cnt=qr[i];
		}
	}
	int idnw=0,idpre=0,idprer=-1;
	for(int i=id+1;i<rn;i++){
		if(tol[i].size()==0) continue;
		idnw=i-1; int j=0;
		while(idnw>=0&&j<tol[i].size()){
			int val=tol[i][j];
			if(isn[val]==1){j++; continue;}
			while(ans[idnw]!=-1){
				idnw--;
				if(idnw<=idprer&&idnw>idpre) idnw=idpre;
			}
			ans[idnw]=val; j++; isn[val]=1;
		}
		idpre=idnw; idprer=i;
	}
	idpre=0; idprer=rn;
	for(int i=id-1;i>=0;i--){
		if(tor[i].size()==0) continue;
		idnw=i+1; int j=0;
		while(idnw<rn&&j<tor[i].size()){
			int val=tor[i][j];
			if(isn[val]==1){j++; continue;}
			while(ans[idnw]!=-1){
				idnw++;
				if(idnw>=idprer&&idnw<idpre) idnw=idpre;
			}
			ans[idnw]=val; j++; isn[val]=1;
		}
		idpre=idnw; idprer=i;
	}
	idnw=0;
	for(int i=0;i<rn;i++){
		if(isn[i]==1) continue;
		for(;idnw<rn;)
			if(ans[idnw]==-1){
				ans[idnw]=i;
				isn[i]=1; idnw++;
				break;
			}else idnw++;
	}
	return ans;
}
vector<int> perm(int n){
	rn=n;
	if(rc==1||rc==2||rc==3)
		return solveBF();
	if(rc==9||rc==10)
		return solveA();
	if(rc==11||rc==12)
		return solveB();
	return solvenplog();
}
