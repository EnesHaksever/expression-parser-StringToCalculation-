#include"strToCalc.h"

bool addAndsubb(std::vector<double> &nums,std::vector<char> &ops){
    int past=0;
    int size=ops.size();
    for(int i=0;i<size;i++){
        if(ops[i-past] == '+'){
            nums[i+1-past]=nums[i-past]+nums[i+1-past];//5*8+8*8+3
            nums.erase(nums.begin()+(i-past));
            ops.erase(ops.begin()+(i-past));
            past++;
        }
        else if(ops[i-past] == '-'){
            nums[i+1-past]=nums[i-past]-nums[i+1-past];
            nums.erase(nums.begin()+(i-past));
            ops.erase(ops.begin()+(i-past));
            past++;
        }
    }
    return true;
}

bool mulAnddiv(std::vector<double> &nums,std::vector<char> &ops){
    int past=0;
    int size=ops.size();
    for(int i=0;i<size;i++){
        if(ops[i-past] == '*'){
            nums[i+1-past]=nums[i-past]*nums[i+1-past];//5*8+8*8+3
            nums.erase(nums.begin()+(i-past));
            ops.erase(ops.begin()+(i-past));
            past++;
        }
        else if(ops[i-past] == '/'){
            if(nums[i+1-past]==0){
                return false;
            }
            nums[i+1-past]=nums[i-past]/nums[i+1-past];
            nums.erase(nums.begin()+(i-past));
            ops.erase(ops.begin()+(i-past));
            past++;
        }
    }
    return true;
}


static bool strTodouble(std::string &str,double &num){
    num = std::stod(str);
    return true;
}
bool sendtovector(std::string &str,std::vector<double> &nums,bool &nkt){
    if(str.empty()||str.back()=='.'){
        return false;
    }
    else{
        double senddouble;
        if(!strTodouble(str,senddouble)){
            return false;
        }
        nums.push_back(senddouble);
        nkt=false;
        str.clear();
        return true;
    }
}

bool stringseparator(std::string str,std::vector<double> &nums,std::vector<char> &ops){
    std::string num;
    bool nokta = false;
    int prarncount=0;
    int start,end;
    for(int i = 0 ;i<str.size();i++){
        if((str[i]=='1'||str[i]=='2'||str[i]=='3'||str[i]=='4'||str[i]=='5'||str[i]=='6'||str[i]=='7'||str[i]=='8'||str[i]=='9'||str[i]=='0'||str[i]=='.') && prarncount==0){ 
            num.push_back(str[i]);
            if(str[i]=='.'){
                if(nokta){ return false; }
                nokta=true;
            }
            if(num[0]=='.') { return false; }
            
        }
        if(str[i]=='+'&& prarncount==0){
            if(!sendtovector(num,nums,nokta)) { return false; }
            ops.push_back('+');
        }
        if(str[i]=='-'&& prarncount==0){
            if(!sendtovector(num,nums,nokta)) { return false; }
            ops.push_back('-');
        }
        if(str[i]=='*'&& prarncount==0){
            if(!sendtovector(num,nums,nokta)) { return false; }
            ops.push_back('*');
        }
        if(str[i]=='/'&& prarncount==0){
            if(!sendtovector(num,nums,nokta)) { return false; }
            ops.push_back('/');
        }
        if(str[i]=='('&& prarncount==0){
            start=i;
            prarncount++;
        }
        else if(str[i]=='('&& prarncount>0){
            prarncount++;
        }
        if(str[i]==')' && prarncount==1){
            std::string newstring;
            prarncount--;
            end = i;
            newstring = str.substr(start+1,end-start-1);
            //std::cout <<std::endl<<newstring<<std::endl;
            num+=std::to_string(strToCalc(newstring));
        }
        else if(str[i]==')'&&prarncount>1){
            prarncount--;

        }
        else{
            continue;
        }    
    }
    if(prarncount!=0){
        return false; 
    } 
    ops.pop_back();
    return true;
}

double strToCalc(std::string str){
    std::vector<double> numbers;
    std::vector<char> operations;
    str.push_back('+');
    if(!stringseparator(str,numbers,operations)){
        std::cout << "There is an incorrect entry, please try again: ";
        std::string newstr;
        std::getline(std::cin,newstr);
        return strToCalc(newstr); 
    }
    else{
        
        if(!mulAnddiv(numbers,operations)){
            std::cout << "You can not divide '0', please try again: ";
            std::string newstr;
            std::getline(std::cin,newstr);
            return strToCalc(newstr);
        }
        else {
            addAndsubb(numbers,operations);
        }
        double result = numbers[0];
        return result;
    }
    
    
}