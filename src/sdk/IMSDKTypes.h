#pragma once

#include <QString>
#include <memory>

// 前向声明
namespace roc::imsdk::model {
    class MessageModel;
    struct SendMessageResponse;
}

/**
 * @brief SDK 相关的数据类型定义
 */

// 登录结果
struct LoginResult {
    bool success;
    QString error;
};

