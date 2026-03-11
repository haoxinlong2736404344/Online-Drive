# ☁️ Online-Drive：基于TCP的Qt网盘系统

![项目语言](https://img.shields.io/badge/language-C%2B%2B-blue)
![框架](https://img.shields.io/badge/framework-Qt-green)
![数据库](https://img.shields.io/badge/database-MySQL-orange)
![协议](https://img.shields.io/badge/protocol-TCP-red)

## 📖 项目简介
这是一个基于TCP协议的网盘系统，包含服务器端和客户端，均在Windows操作系统下使用Qt框架开发。用户可以通过客户端上传、下载、管理云端文件。

## ✨ 功能特性
- ✅ **用户注册/登录**：安全的账户认证系统
- ✅ **文件上传**：支持断点续传
- ✅ **文件下载**：支持多线程下载
- ✅ **文件管理**：新建文件夹、重命名、删除、移动
- ✅ **分享功能**：生成分享链接（如有）
- ✅ **传输队列**：批量文件传输管理

## 🛠️ 技术栈
| 组件 | 技术 |
|------|------|
| 编程语言 | C++ |
| 开发框架 | Qt 5.x (Widgets模块) |
| 网络通信 | TCP Socket (QTcpSocket/QTcpServer) |
| 数据库 | MySQL 8.0 |
| 数据库驱动 | QMYSQL |
| 开发环境 | Qt Creator / Visual Studio |

## 🏗️ 系统架构
