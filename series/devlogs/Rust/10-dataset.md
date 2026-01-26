---
title: 10. Rust Sets, Graphs and Miscellaneous Data Structures
date: 2025-10-10 15:32:51
---


## BinaryHeap

Rust 中的 BinaryHeap 可以用于定义和管理优先级。它本质上是一个最大堆数据结构，默认根据元素的 Ord trait（可比较特性）来维护优先级，其中根节点（可通过 peek() 访问）始终为最大元素。这使得它特别适合优先级队列的实现，其中高优先级元素优先被处理。

```rs
use std::cmp::Ordering;
use std::collections::BinaryHeap;

// 自定义任务类型
#[derive(Debug, Eq, PartialEq)]
struct Task {
    priority: i32,  // 优先级：值越大越优先
    name: String,
}

// 实现 Ord：按优先级降序比较（高优先级先）
impl Ord for Task {
    fn cmp(&self, other: &Self) -> Ordering {
        other.priority.cmp(&self.priority)  // 反转以实现最大堆效果
    }
}

impl PartialOrd for Task {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}

fn main() {
    let mut heap: BinaryHeap<Task> = BinaryHeap::new();
    
    // 插入任务
    heap.push(Task { priority: 5, name: "高优先任务".to_string() });
    heap.push(Task { priority: 2, name: "低优先任务".to_string() });
    heap.push(Task { priority: 8, name: "最高优先任务".to_string() });
    
    // 处理最高优先级任务
    while let Some(task) = heap.pop() {
        println!("处理任务: {} (优先级: {})", task.name, task.priority);
    }
}
```

## BTreeMap 的概述

在 Rust 标准库的 std::collections 模块中，BTreeMap 是一种基于 B 树算法实现的有序映射（map）数据结构。它存储键值对（key-value pairs），其中键必须实现 Ord trait 以支持排序。BTreeMap 维护键的有序性，支持高效的范围查询和迭代。该结构的时间复杂度如下：

1. 插入、删除、查找：O(log n)
2. 范围迭代：O(log n + k)，其中 k 为结果数量

`BTreeMap` 适用于需要键排序或范围操作的场景，而非无序访问。

```rs
use std::collections::BTreeMap;

fn main() {
    let mut map: BTreeMap<&str, i32> = BTreeMap::new();
    map.insert("apple", 1);
    map.insert("banana", 2);
    map.insert("cherry", 3);

    println!("映射大小: {}", map.len()); // 输出: 3
    for (key, value) in map.iter() {
        println!("{}: {}", key, value); // 按键序: apple, banana, cherry
    }
}
```

### 适用场景

BTreeMap 在以下情况下特别有用：

1. 有序键访问：如字典或配置管理，需要按键字母顺序遍历。
2. 范围查询：如日志系统，按时间戳范围检索条目。
3. 磁盘友好操作：B 树设计适合大容量数据，平衡内存使用。
4. 排序需求：优于 HashMap，但若无序性要求，则后者更高效。