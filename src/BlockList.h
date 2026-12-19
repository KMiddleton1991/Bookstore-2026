#pragma once
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include "MemoryRiver.h"
template<int key_len = 64, int block_size = 300>
class BlockList {
private:
    struct Entry {
        char key[key_len + 1] {};
        int value;
        bool operator<(const Entry& other) const {
            if (std::strcmp(key, other.key) == 0) {
                return value < other.value;
            } else {
                return std::strcmp(key, other.key) < 0;
            }
        }
        bool operator==(const Entry& other) const {
            return (std::strcmp(key, other.key) == 0) && value == other.value;
        }
        bool operator>(const Entry& other) const {
            return other < *this;
        }
        bool operator!=(const Entry& other) const {
            return !(*this == other);
        }
    };
    struct Block {
        int size = 0;
        int next = -1;
        Entry block[block_size + 1] {};
    };
    MemoryRiver<Block> blocks; // 表头的第一个int存储块状链表的首块在文件中的偏移量
    void split(int pos, Block& oldBlock) {
        Block newBlock;
        for (int i = oldBlock.size / 2; i < oldBlock.size; i++) {
            newBlock.block[i - oldBlock.size / 2] = oldBlock.block[i];
        }
        newBlock.size = oldBlock.size - oldBlock.size / 2;
        oldBlock.size /= 2;
        newBlock.next = oldBlock.next;
        oldBlock.next = blocks.write(newBlock);
        blocks.update(oldBlock, pos);
    }
    void merge(int pos, Block& oldBlock) {
        while (oldBlock.next != -1) {
            Block nextBlock;
            blocks.read(nextBlock, oldBlock.next);
            if (nextBlock.size + oldBlock.size > block_size) {
                break;
            }
            for (int i = oldBlock.size; i < nextBlock.size + oldBlock.size; i++) {
                oldBlock.block[i] = nextBlock.block[i - oldBlock.size];
            }
            oldBlock.size += nextBlock.size;
            oldBlock.next = nextBlock.next;
        }
        blocks.update(oldBlock, pos);
    }
public:
    explicit BlockList(const std::string& filename) : blocks(filename) {
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            blocks.initialise();
        }
    }
    void insert(const std::string& index, int value) {
        Entry newEntry;
        std::strcpy(newEntry.key, index.c_str());
        newEntry.value = value;
        int pos;
        blocks.get_info(pos, 1);
        // border case: Blocklist still empty;
        if (pos == 0) {
            Block tmp;
            tmp.block[0] = newEntry;
            tmp.size = 1;
            pos = blocks.write(tmp);
            blocks.write_info(pos, 1);
            return;
        }
        // locate
        Block tmp;
        blocks.read(tmp, pos);
        while (tmp.next != -1 && (tmp.size == 0 || tmp.block[tmp.size - 1] < newEntry)) {
            pos = tmp.next;
            blocks.read(tmp, pos);
        }
        int id = std::lower_bound(tmp.block, tmp.block + tmp.size, newEntry) - tmp.block;
        if (id < tmp.size && tmp.block[id] == newEntry) {
            return;
        }
        // insert
        for (int i = tmp.size; i > id; i--) {
            tmp.block[i] = tmp.block[i - 1];
        }
        tmp.block[id] = newEntry;
        tmp.size++;
        // update
        if (tmp.size > block_size) {
            split(pos, tmp);
        } else {
            blocks.update(tmp, pos);
        }
    }
    void erase(const std::string& index, int value) {
        Entry oldEntry;
        std::strcpy(oldEntry.key, index.c_str());
        oldEntry.value = value;
        int pos;
        blocks.get_info(pos, 1);
        // border case: Blocklist still empty;
        if (pos == 0) {
            return;
        }
        // locate
        Block tmp;
        blocks.read(tmp, pos);
        while (tmp.next != -1 && (tmp.size == 0 || tmp.block[tmp.size - 1] < oldEntry)) {
            pos = tmp.next;
            blocks.read(tmp, pos);
        }
        int id = std::lower_bound(tmp.block, tmp.block + tmp.size, oldEntry) - tmp.block;
        if (id == tmp.size || tmp.block[id] != oldEntry) {
            return;
        }
        // delete
        for (int i = id; i < tmp.size - 1; i++) {
            tmp.block[i] = tmp.block[i + 1];
        }
        tmp.size--;
        // update
        merge(pos, tmp);
    }
    std::vector<int> find(const std::string& index) {
        std::vector<int> list;
        Entry target;
        std::strcpy(target.key, index.c_str());
        target.value = 0;
        int pos;
        blocks.get_info(pos, 1);
        // border case
        if (pos == 0) {
            return list;
        }
        // locate
        Block tmp;
        blocks.read(tmp, pos);
        while (tmp.next != -1 && (tmp.size == 0 || tmp.block[tmp.size - 1] < target)) {
            pos = tmp.next;
            blocks.read(tmp, pos);
        }
        int id = std::lower_bound(tmp.block, tmp.block + tmp.size, target) - tmp.block;
        while (pos != -1) {
            blocks.read(tmp, pos);
            for (int i = id; i < tmp.size; i++) {
                if (std::strcmp(tmp.block[i].key, index.c_str()) != 0) {
                    return list;
                }
                list.push_back(tmp.block[i].value);
            }
            pos = tmp.next;
            id = 0;
        }
        return list;
    }
};