#include <cstdlib>
#include <odb/database.hxx>
#include <odb/mysql/database.hxx>
#include "student-odb.hxx"
#include "student.hxx"
#include <gflags/gflags.h>
#include <iostream>
DEFINE_string(ip, "127.0.0.1", "这是mysql服务器地址");
DEFINE_int32(port, 0, "这是mysql服务器端口");
DEFINE_string(db, "TestDB", "数据库默认库名称");
DEFINE_string(user, "root", "这是mysql用户名");
DEFINE_string(pswd, (std::getenv("MYSQL_PASSWORD") ? std::getenv("MYSQL_PASSWORD") : ""), "这是mysql密码");
DEFINE_string(cset, "utf8", "这是mysql客户端字符集");
DEFINE_int32(max_pool, 3, "这是mysql连接池最大连接数量");

void insert_classes(odb::mysql::database &db)
{
    try
    {
        // 开启事务
        odb::transaction trans(db.begin());

        Classes c1("一版");
        Classes c2("2版");

        db.persist(c1);
        db.persist(c2);

        // 提交事务
        trans.commit();
    }
    catch (std::exception &e)
    {
        std::cout << "插入数据出错" << e.what() << std::endl;
    }
}
void insert_student(odb::mysql::database &db)
{
    try
    {
        // 开启事务
        odb::transaction trans(db.begin());

        Student c1(1, "张三", 18, 1);
        Student c2(2, "李四", 18, 1);
        Student c3(3, "5", 18, 1);
        Student c4(4, "66", 18, 1);

        db.persist(c1);
        db.persist(c2);
        db.persist(c3);
        db.persist(c4);

        // 提交事务
        trans.commit();
    }
    catch (std::exception &e)
    {
        std::cout << "插入学生数据出错" << e.what() << std::endl;
    }
}
Student select_student(odb::mysql::database &db)
{
    Student res;
    try
    {
        // 开启事务
        odb::transaction trans(db.begin());
        typedef odb::query<Student> query;
        typedef odb::result<Student> result;
        result r(db.query<Student>(query::name == "张三"));
        if(r.size()!=1)
        {
            std::cout<<"数据量不对!\n";
            return Student();
        }
        res=*r.begin();


        // 提交事务
        trans.commit();
    }
    catch (std::exception &e)
    {
        std::cout << "更新学生数据出错" << e.what() << std::endl;
    }
    return res;
}
void update_student(odb::mysql::database &db,Student &stu)
{
    try
    {
        // 开启事务
        odb::transaction trans(db.begin());
        db.update(stu);

        // 提交事务
        trans.commit();
    }
    catch (std::exception &e)
    {
        std::cout << "更新学生数据出错" << e.what() << std::endl;
    }
}
void remove_student(odb::mysql::database &db)
{
        try
    {
        // 开启事务
        odb::transaction trans(db.begin());
        typedef odb::query<Student> query;
        db.erase_query<Student>(query::name=="张三");

        // 提交事务
        trans.commit();
    }
    catch (std::exception &e)
    {
        std::cout << "更新学生数据出错" << e.what() << std::endl;
    }
}
void classes_student1(odb::mysql::database &db)
{
    try
    {
        // 开启事务
        odb::transaction trans(db.begin());
        typedef odb::query<classes_student> query;
        typedef odb::result<classes_student> result;
        result r(db.query<classes_student>(query::Student::name == "张三"));
        for (const auto &stu : r)
        {
            std::cout << stu._name << " " << stu._classes_name << std::endl;
        }

        // 提交事务
        trans.commit();
    }
    catch (std::exception &e)
    {
        std::cout << "查询学生班级信息出错" << e.what() << std::endl;
    }
}
int main(int argc, char *argv[])
{
    google::ParseCommandLineFlags(&argc, &argv, true);
    // 1. 构造连接池工厂配置对象
    std::unique_ptr<odb::mysql::connection_pool_factory> cpf(
        new odb::mysql::connection_pool_factory(FLAGS_max_pool, 0));
    // 2. 构造数据库操作对象
    odb::mysql::database db(
        FLAGS_user,
        FLAGS_pswd,
        FLAGS_db,
        FLAGS_ip,
        FLAGS_port,
        "",
        FLAGS_cset,
        0,
        std::move(cpf));
    // 3. 插入学生，事务在函数内开启并提交
    // insert_student(db);
    auto stu = select_student(db);
    stu.age(12);
    
    update_student(db,stu);
    return 0;
}
