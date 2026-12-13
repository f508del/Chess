//
//  ChessFile.cpp
//  Chess
//
//  Created by Trevor Phillips on 2026-11-15.
//

#include "ChessFile.hpp"
#include <algorithm>

using namespace Chess;
using namespace std;

vector<File> Chess::allFiles()
{
    vector<File> files{
        File::A,
        File::B,
        File::C,
        File::D,
        File::E,
        File::F,
        File::G,
        File::H};
    return files;
}

vector<File> Chess::allFilesExcept(const File file)
{
    vector<File> files = allFiles();
    
    for (auto fileIterator = files.begin(); fileIterator != files.end(); ++fileIterator)
    {
        if (file == *fileIterator)
        {
            files.erase(fileIterator);
            return files;
        }
    }
    
    return files;
}

vector<File> Chess::allFilesIncreasingGreaterThan(const File file)
{
    vector<File> files = allFiles();
    vector<File> resultFiles;
    bool reachedStartPoint = false;
    
    for (auto fileIterator = files.begin(); fileIterator != files.end(); ++fileIterator)
    {
        if (reachedStartPoint)
        {
            resultFiles.push_back(*fileIterator);
        }
        if (file == *fileIterator)
        {
            reachedStartPoint = true;
        }
    }
    
    return resultFiles;
}

vector<File> Chess::allFilesDecreasingLessThan(const File file)
{
    vector<File> files = allFiles();
    vector<File> resultFiles;
    bool reachedStartPoint = false;
    
    for (auto fileIterator = files.rbegin(); fileIterator != files.rend(); ++fileIterator)
    {
        if (reachedStartPoint)
        {
            resultFiles.push_back(*fileIterator);
        }
        if (file == *fileIterator)
        {
            reachedStartPoint = true;
        }
    }
    
    return resultFiles;
}

vector<File> Chess::allFilesWithinOneStepFrom(const File file)
{
    switch (file)
    {
        case File::A:
            return {File::A, File::B};
        case File::B:
            return {File::A, File::B, File::C};
        case File::C:
            return {File::B, File::C, File::D};
        case File::D:
            return {File::C, File::D, File::E};
        case File::E:
            return {File::D, File::E, File::F};
        case File::F:
            return {File::E, File::F, File::G};
        case File::G:
            return {File::F, File::G, File::H};
        case File::H:
            return {File::G, File::H};
    }
    return vector<File>();
}

vector<File> Chess::allFilesBetween(const File start, const File end)
{
    if (start == end)
        return {};
    
    bool started = false;
    vector<File> files = allFiles();
    vector<File> resultFiles;
    bool willNeedReversing = false;
    
    for (auto fileIterator = files.begin(); fileIterator != files.end(); fileIterator++)
    {
        if (!started && ((start == *fileIterator) || (end == *fileIterator)))
        {
            started = true;
            if (start != *fileIterator)
            {
                willNeedReversing = true;
            }
            continue;
        }
        if (started && ((start == *fileIterator) || (end == *fileIterator)))
        {
            break;
        }
        if (started)
        {
            resultFiles.push_back(*fileIterator);
        }
    }
    
    if (willNeedReversing)
    {
        reverse(resultFiles.begin(), resultFiles.end());
    }
    
    return resultFiles;
}
