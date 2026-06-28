#include "FileSystem.hpp"
// #include <sstream>
  


File::File(string initial_Message) : version_map(101){      
    root = new TreeNode(0, "", initial_Message);
    root->snapshot_timestamp = time(nullptr);
    active_version = root;      
    version_map.put(0, root);   
    total_versions = 1; 
    last_modified = time(nullptr);
}   




//-------------------------------- Commands----     
void FileSystem::create(string filename1){     
    if(files.find(filename1) != files.end()){
        cout << "Error: file already exists!!!" << endl;        
        return; 
    }
    files[filename1] = new File();       
    cout << "File " << filename1 << " created  succesfully!" << endl;   
};

void FileSystem::read(string filename1){
    if(!files.count(filename1)){cout << "File not in storage!!" << endl; return;} 
    cout << files[filename1]->active_version->content << "\n";   
};
   
void FileSystem::insert(string filename1, string content){
    if(!files.count(filename1)){ cout << "File not in storage!!"<< endl; return;}
    File* f = files[filename1];  
    TreeNode* av1 = f->active_version;
    if(av1->snapshot_timestamp != 0){      
        TreeNode* newNode = new TreeNode(f->total_versions++, av1->content + content);
        newNode->parent = av1;
        av1->children.push_back(newNode);
        f->active_version = newNode;
        f->version_map.put(newNode->version_id, newNode);
    } 
    else{
        av1->content += content;
    }
     f->last_modified = time(nullptr);
}

void FileSystem::update(string filename1, string content){
    if(!files.count(filename1)){
        cout << "File not in storage!"<< endl;
        return;}
    File* f = files[filename1];
    TreeNode* av1 = f->active_version;
    if(av1->snapshot_timestamp != 0){
        TreeNode* newNode = new TreeNode(f->total_versions++, content);
        newNode->parent = av1;
        av1->children.push_back(newNode);
        f->active_version = newNode;
        f->version_map.put(newNode->version_id, newNode);
    }else{
        av1->content = content;
    }
    f->last_modified = time(nullptr);
};   


//------------------------------------------
void FileSystem::snapshot(string filename1, string message1){
    if(!files.count(filename1)){cout << "File not in storage" << endl; return;}
    TreeNode* av1 = files[filename1]->active_version;
    av1->snapshot_timestamp = time(nullptr);
    av1->message = message1;
;}


/// ----------------------------------
void FileSystem::rollback(string filename1, int versionID){
    if(!files.count(filename1)){cout << "File not in storage!!" << endl; return;}
    File* f = files[filename1];
    if(versionID == -1){
        if(f->active_version->parent) f->active_version = f->active_version->parent;
    } else {
        TreeNode* node = f->version_map.get(versionID);
        if(node) f->active_version = node;
        else cout << "Version not found" << endl;
    }
}


void FileSystem::history(string filename1){
    if(!files.count(filename1)){cout << "File not in storage!!" << endl; return;}
    TreeNode* node = files[filename1]->active_version;
    while (node){
        if(node->snapshot_timestamp != 0){
            cout << "Ver " << node->version_id << " | "
                 << ctime(&node->snapshot_timestamp) << " | "
                 << node->message << endl;
        }
        node = node->parent;
    }
}


// -------------------------------- main fns:



void FileSystem::recentFiles(int num){
    MaxHeap heap;
    for(auto &p : files){
        HeapNode node;
        node.filename = p.first;
        node.metric = (int)p.second->last_modified; //doubt 3: time in int works?
        heap.insert(node);
    }

    vector<HeapNode> top = heap.topK(num);
    for(auto &n : top){
        cout << n.filename << " (last modified: " << n.metric << ")\n";
    }
}


void FileSystem::biggestTrees(int num){
    MaxHeap heap;
    for(auto &p123 : files){
        HeapNode node;
        node.filename = p123.first;
        node.metric = p123.second->total_versions;
        heap.insert(node);
    }

    vector<HeapNode> top = heap.topK(num);
    for(auto &n1 : top){
        cout << n1.filename << " (versions : " << n1.metric << ")\n";
    }
}



//--------------------------- final - 2
void FileSystem::run(){ //main
    string line;
    while (true){
        if(!getline(cin, line)) break;
        if(line.empty()) continue;

        size_t pos1 = line.find(' ');
        string cmd = (pos1 == string::npos) ? line : line.substr(0, pos1);

        if(cmd == "CREATE"){
            string filename = line.substr(pos1 + 1);
            create(filename);
        }

 
 
        else if(cmd == "READ"){
            string filename = line.substr(pos1 + 1);
            read(filename);
        }
        else if(cmd == "INSERT"){
            size_t pos2 = line.find(' ', pos1 + 1);
            string filename = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string content = line.substr(pos2 + 1);
            insert(filename, content);
        }
        else if(cmd == "UPDATE"){
            size_t pos2 = line.find(' ', pos1 + 1);
            string filename = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string content = line.substr(pos2 + 1);
            update(filename, content);
        }




        ///---------------------------------------
        else if(cmd == "SNAPSHOT") {
            size_t pos2 = line.find(' ', pos1 + 1);
            string filename = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string msg = line.substr(pos2 + 1);
            snapshot(filename, msg);
        }

        //-------------------------------------------
        else if(cmd == "ROLLBACK"){
            size_t pos2 = line.find(' ', pos1 + 1);
            string filename = line.substr(pos1 + 1, (pos2 == string::npos ? line.size() : pos2) - pos1 - 1);
            if(pos2 != string::npos){
                int id = stoi(line.substr(pos2 + 1));
                rollback(filename, id);
            } else {
                rollback(filename);
            }
        }
        else if(cmd == "HISTORY"){
            string filename = line.substr(pos1 + 1);
            history(filename);
        }
        


        //--------------------------------------
        else if(cmd == "RECENT"){
            size_t pos2 = line.find(' ', pos1 + 1);
            string next = line.substr(pos1 + 1, pos2 - pos1 - 1);
            if(next == "FILES" || next == "FILE"){
                int num = stoi(line.substr(pos2 + 1));
                recentFiles(num);
            }
        }
        else if(cmd == "BIGGEST"){
            size_t pos2 = line.find(' ', pos1 + 1);
            string next = line.substr(pos1 + 1, pos2 - pos1 - 1);
            if(next == "TREES" || next == "TREE"){
                int num = stoi(line.substr(pos2 + 1));
                biggestTrees(num);
            }
        }
        //--------------------------------------

        else if(cmd == "TEST"){
            cout << "Testback"<< endl;
        }
        else if(cmd == "EXIT"){
            break;
        }
        else{
            cout << "cmd not found/available" << endl;
        }
    }
}
