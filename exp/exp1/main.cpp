#include <iostream>
#include <string>
#include <cctype>
#include "../mystl/stack.hpp"
using namespace std;

int getPri(char op){
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    return 0;
}

double calc(double a, double b, char op){
    if(op == '+') return a+b;
    if(op == '-') return a-b;
    if(op == '*') return a*b;
    if(op == '/'){
        if(b == 0) {
            cerr << "除零错误！" << endl;
            return 1e99;
        }
        return a / b;
    }
    return 0;
}

double eval(string s){
    Stack<double> numSt;
    Stack<char> opSt;
    int n = s.size();
    for(int i=0;i<n;i++){
        if(s[i] == ' ') continue;

        if(isdigit(s[i]) || s[i]=='.'){
            double val = 0;
            double frac = 0.1;
            bool dot = false;
            while(i<n && (isdigit(s[i]) || s[i]=='.')){
                if(s[i]=='.'){
                    dot=true;
                    i++;
                    continue;
                }
                if(!dot)
                    val = val*10 + s[i]-'0';
                else {
                    val += (s[i]-'0')*frac;
                    frac *=0.1;
                }
                i++;
            }
            i--;
            numSt.push(val);
        }
        else if(s[i] == '('){
            opSt.push('(');
        }
        else if(s[i] == ')'){
            while(!opSt.empty() && opSt.top()!='('){
                char op = opSt.top();
                opSt.pop();
                if(numSt.size()<2){
                    cerr<<"缺操作数"<<endl;
                    return 1e99;
                }
                double b=numSt.top(); numSt.pop();
                double a=numSt.top(); numSt.pop();
                double res = calc(a,b,op);
                if(res>1e90) return 1e99;
                numSt.push(res);
            }
            if(opSt.empty()){
                cerr<<"括号不匹配"<<endl;
                return 1e99;
            }
            opSt.pop();
        }
        else if(s[i] == '+'||s[i]=='-'||s[i]=='*'||s[i]=='/'){
            while(!opSt.empty() && opSt.top()!='(' && getPri(opSt.top())>=getPri(s[i])){
                char op = opSt.top();
                opSt.pop();
                if(numSt.size()<2){
                    cerr<<"缺操作数"<<endl;
                    return 1e99;
                }
                double b=numSt.top(); numSt.pop();
                double a=numSt.top(); numSt.pop();
                double res = calc(a,b,op);
                if(res>1e90) return 1e99;
                numSt.push(res);
            }
            opSt.push(s[i]);
        }
        else{
            cerr<<"非法字符："<<s[i]<<endl;
            return 1e99;
        }
    }

    while(!opSt.empty()){
        char op = opSt.top();
        opSt.pop();
        if(op == '('){
            cerr<<"括号不匹配"<<endl;
            return 1e99;
        }
        if(numSt.size()<2){
            cerr<<"缺操作数"<<endl;
            return 1e99;
        }
        double b=numSt.top(); numSt.pop();
        double a=numSt.top(); numSt.pop();
        double res = calc(a,b,op);
        if(res>1e90) return 1e99;
        numSt.push(res);
    }

    if(numSt.size() !=1){
        cerr<<"表达式错误"<<endl;
        return 1e99;
    }
    return numSt.top();
}

int main(){
    string line;
    cout << "请输入表达式：" << endl;
    while(getline(cin,line)){
        if(line == "exit") break;
        double ans = eval(line);
        if(ans < 1e90)
            cout << "结果：" << ans << endl;
        cout << "-------------------" << endl;
        cout << "请输入表达式：" << endl;
    }
    return 0;
}
