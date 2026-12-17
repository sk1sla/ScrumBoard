#include <gtest/gtest.h>
#include "Board.h"
#include <cstdio>
#include <fstream>

//тесты разрабов

TEST(BoardTest, AddDeveloper) {
    Board board;

    int id = board.add_developer("sk1sla");
    
    EXPECT_EQ(id, 1);
    
    std::vector<Developer> devs = board.get_developers();
    EXPECT_EQ(devs.size(), 1);
    EXPECT_EQ(devs[0].name, "sk1sla");
}

TEST(BoardTest, RemoveDeveloper) {
    Board board;

    int id = board.add_developer("sk1sla");
    
    bool not_sk1sla = board.remove_developer(67);
    EXPECT_FALSE(not_sk1sla);
    
    bool real_sk1sla = board.remove_developer(id);
    EXPECT_TRUE(real_sk1sla);
    
    EXPECT_EQ(board.get_developers().size(), 0);
}

//тесты задач

TEST(BoardTest, AddTask) {
    Board board;
    
    int id = board.add_task("Task 1", "Description 1");
    
    EXPECT_EQ(id, 1);
    
    std::vector<Task> tasks = board.get_tasks();

    EXPECT_EQ(tasks.size(), 1);
    EXPECT_EQ(tasks[0].title, "Task 1");
    EXPECT_EQ(tasks[0].description, "Description 1");
}

TEST(BoardTest, RemoveTask) {
    Board board;
    
    int id = board.add_task("Task 1", "Description 1");
    
    bool not_task = board.remove_task(67);
    EXPECT_FALSE(not_task);
    
    bool real_task = board.remove_task(id);
    EXPECT_TRUE(real_task);
    
    EXPECT_EQ(board.get_tasks().size(), 0);
}

//тесты статусов

TEST(BoardTest, AssignTask) {
    Board board;

    int devId = board.add_developer("sk1sla");
    int taskId = board.add_task("Task 1", "Descr 1");
    
    bool not_assigned = board.assign_task(67, devId);
    EXPECT_FALSE(not_assigned);
    
    bool assigned = board.assign_task(taskId, devId);
    EXPECT_TRUE(assigned);
    
    std::vector<Task> tasks = board.get_tasks();
    EXPECT_EQ(tasks[0].devId, devId);
    EXPECT_EQ(tasks[0].status, TaskStatus::Assigned);
}

TEST(BoardTest, ChangeStatus) {
    Board board;
    int taskId = board.add_task("Task 1", "Desc");
    
    bool true_change = board.change_status(taskId, TaskStatus::Assigned);
    EXPECT_TRUE(true_change);
    
    std::vector<Task> tasks = board.get_tasks();
    EXPECT_EQ(tasks[0].status, TaskStatus::Assigned);
}

//форматирование задания при удалении разраба

TEST(BoardTest, RemoveDeveloper_ReturnsTasksToBacklog) {
    Board board;
    int devId = board.add_developer("sk1sla");
    int taskId = board.add_task("Task 1", "Descr 1");
    
    board.assign_task(taskId, devId);
    
    board.remove_developer(devId);
    
    std::vector<Task> tasks = board.get_tasks();
    
    EXPECT_EQ(tasks.size(), 1); 
    EXPECT_EQ(tasks[0].devId, -1); 
    EXPECT_EQ(tasks[0].status, TaskStatus::Backlog); 
}

//тесты загрузки+сохранения

TEST(BoardTest, SaveAndLoad) {
    Board board1;
    
    int devId = board1.add_developer("sk1sla");
    int taskId = board1.add_task("Task 1", "Descr 1");
    board1.assign_task(taskId, devId);

    board1.save_to_file("test_data.json");

    Board board2;
    board2.load_from_file("test_data.json");
    
    std::vector<Developer> devs2 = board2.get_developers();
    std::vector<Task> tasks2 = board2.get_tasks();
    
    EXPECT_EQ(devs2.size(), 1);
    EXPECT_EQ(devs2[0].name, "sk1sla");
    
    EXPECT_EQ(tasks2.size(), 1);
    EXPECT_EQ(tasks2[0].title, "Task 1");
    EXPECT_EQ(tasks2[0].description, "Descr 1");
    EXPECT_EQ(tasks2[0].devId, devId);
    
    std::remove("test.json");
}

//тест загрузки с плохого файла
TEST(BoardTest, BadData) {
    Board board;

    EXPECT_NO_THROW(board.load_from_file("no_file.json"));

    std::ofstream file("bad_data.json");
    file << "{ broken json ";
    file.close();
    EXPECT_NO_THROW(board.load_from_file("bad_data.json"));
}