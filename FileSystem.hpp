#ifndef FILE_SYSTEM_HPP
#define FILE_SYSTEM_HPP

#include "DataStructures.hpp"   
#include <unordered_map>  

class File {
public: 
    TreeNode* root;
    TreeNode* active_version;     
    HashMap version_map;
    int total_versions;   
    time_t last_modified;  

    File(string initMessage = "Initial snapshot");
};  

class FileSystem {
private:   
    unordered_map<string, File*> files;

public:
    void create(string filename);
    void read(string filename);
    void insert(string filename, string content);
    void update(string filename, string content);

    void snapshot(string filename, string message);

    void rollback(string filename, int versionID = -1);
    void history(string filename);



    //Analytics ------
    void recentFiles(int num);
    void biggestTrees(int num);



    void run();
};

#endif
 