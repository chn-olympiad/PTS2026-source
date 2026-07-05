#include "perm.h"
#include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <string>
#include <cstdio>
const int NNN = 3e4+52;
struct number_use{
	int ijk,l,r,add_l,add_r,fl,fr;
	bool flag,fixl,fixr;
}S[NNN];
char ABC_mark,way_to_do;
void init(int c, int t) {
	if(c == 9 || c == 10)ABC_mark = 'A';
	else if(c == 11 || c == 12)ABC_mark = 'B';
	else if(c == 13 || c == 14)ABC_mark = 'C';
	else ABC_mark = 'O';
	
	if(c >= 1 && c <= 3){
		way_to_do = 'b';//bao4li4
	}else if(c >= 4 && c <= 8){
		way_to_do = 'y';//you1hua4
	}else way_to_do = ABC_mark;//kan4 tian1 yi4
    return;
}
std::vector<int> perm(int n) {
	if(n <= 3){
		std::vector<int> ans_b(n);//cu3 cun2
		//bool no_need_to_did[16];
    	//int now_max = n-1;
    	//for(int i = 0; i <= 12;i++){
    	//	no_need_to_did[i] = false;
    	//}
    									//std::cout<<"line35"<<std::endl;
    	ans_b[n-1] = query(0,n-2);
    	//if(ans_b[n-1] == now_max){
    	//	no_need_to_did[n-1] = true;
    	//	now_max--;
    	//}
    									//std::cout<<"line41"<<std::endl;
    	ans_b[0] = query(1,n-1);
    	//if(ans_b[0] == now_max){
    	//	no_need_to_did[0] = true;
    	//	now_max--;
    	//}
    	//if(ans_b[n-1] == now_max){
    	//	no_need_to_did[n-1] = true;
    	//	now_max--;
    	//}
    	
    	
    	
    	//int next_x = int(no_need_to_did[0]),next_y = n - 1 - int(no_need_to_did[n-1]);
    	
    	for(int i = 0; i < n; i++){
    		if(i != ans_b[0] && i != ans_b[n-1]){
    			ans_b[1] = i;
    			//std::cout<<"@@@"<<std::endl;
    			return ans_b;
    		}
    	}
    } else {
    	std::vector<int> ans_b(n);//cu3 cun2
    	bool ppt[NNN];
    	for(int i = 0; i <= n; i++){
    		ppt[i] = false;
    		S[i].ijk = -1;
    		S[i].l = 0;
    		S[i].r = n-1;
    		S[i].add_l = 0;
    		S[i].add_r = n-1;
    		S[i].fl = NNN;
    		S[i].fr = -1;
    		S[i].fixl = false;
    		S[i].fixr = false;
    		S[i].flag = true;
    	}
    	while(S[0].l <= S[0].r){
    		int mid = (S[0].l + S[0].r) / 2;
    										//std::cout<<"line81"<<std::endl;
    		int q = query(S[0].l,mid);
    		if(q == 0){
    			S[0].l = mid + 1;
    		}
    		else
    		{
    			S[0].r = mid - 1;
    			S[0].ijk = mid;
    		}
    	}
    	ppt[S[0].ijk] = true;
    	ans_b[S[0].ijk] = 0;
    	S[1].fl = S[0].ijk;
    	S[1].fr = S[0].ijk;
    	S[1].add_l = S[1].l;
    	S[1].add_r = S[1].r;
    	for(int i = 1; i <= n-1; i++){
    		if(S[i].fl == S[i].l){
    			S[i].fixl = true;
    		}
    		if(S[i].fr == S[i].r){
    			S[i].fixr = true;
    		}//
    		
    		while(S[i].flag){
    			int mid = (S[i].add_l + S[i].add_r) / 2;
    			int q;
    			std::cout<<S[i].fl<<" "<<S[i].fr<<" "<<i<<" "<<mid<<std::endl;
    			if(S[i].fixl && S[i].fixr){
    											//std::cout<<"line108"<<std::endl;
    				q = query(S[i].fl,S[i].fr);
    				if(q == i){
    					break;
    				}else{
    					S[i].flag = false;
    					break;
    				}
    			}
    			if(S[i].fixl){
    				if(mid <= S[i].fr && S[i].fl<= mid){
    					mid = S[i].fr;
    					S[i].fixr = true;
    					
    				}
    												//std::cout<<"line122"<<std::endl;
    				q = query(S[i].add_l,mid);
    				if(q == i){
    					S[i].add_l = mid + 1;
    				}else{
    					if(!S[i].fixr)S[i].r = mid - 1;
    					else S[i].r = S[i].fr;
    					S[i].add_r= S[i].r;
    					S[i].ijk = mid;
    													//std::cout<<"line131"<<S[i].ijk<<std::endl;
    				}
    			}else if(S[i].fixr){
    				if(mid >= S[i].fl && mid <= S[i].fr){
    					mid = S[i].fl;
    					S[i].fixl = true;
    					//std::cout<<"???"<<std::endl;
    				}
    												//std::cout<<"line137"<<std::endl;
    												//std::cout<<mid<<" "<<S[i].r<<" "<<i<<std::endl;
    				q = query(mid,S[i].add_r);
    				if(q == i){
    					S[i].add_r = mid - 1;
    				}else{
    					if(!S[i].fixl)S[i].l = mid + 1;
    					else S[i].l = S[i].fl;
    					
    					S[i].add_l = S[i].l;
    					S[i].ijk = mid;
    													//std::cout<<"line150"<<S[i].ijk<<std::endl;
    				}
    			} else {
								    			//std::cout<<"line149"<<std::endl;
    				q = query(S[i].l,S[i].fr);
    				if(q <= i){
    					S[i].l = S[i].fl;
    					S[i].add_l = S[i].fl;
    					S[i].fixl = true;
    				}else{
    					S[i].r = S[i].fr;
    					S[i].add_r = S[i].fr;
    					S[i].fixr = true;
    				}
    			}
    		}
    		//std::cout<<S[i].ijk<<std::endl;
    		if(S[i].add_l == S[i].add_r && query(S[i].add_l,S[i].add_l) > i){
    			S[i].ijk = S[i].add_l;
    		}
    		if(S[i].flag){
    			ans_b[S[i].ijk] = i;
    			ppt[S[i].ijk] = true;

    			S[i+1].fl = std::min(S[i].ijk,S[i].fl);
    			
    			S[i+1].fr = std::max(S[i].ijk,S[i].fr);
    			
    			//std::cout<<S[i+1].fl<<"e"<<S[i+1].fr<<std::endl;
    			//std::cout<<S[i].fl<<"e"<<S[i].fr<<" "<<S[i].ijk<<std::endl;
    		}else{
    			for(int j = S[i].fl+1; j < S[i].fr; j++){
    				if(!ppt[j]){
    					ppt[j] = true;
    					ans_b[j] = i;
    				}
    			}
    			S[i+1].fl = S[i].fl;
    			S[i+1].fr = S[i].fr;
    		}
    	}
    return ans_b;
    }
    return std::vector<int>{4, 2, 5, 3, 0, 1};
}
