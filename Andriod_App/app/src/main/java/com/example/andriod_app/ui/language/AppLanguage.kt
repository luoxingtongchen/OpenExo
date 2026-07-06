package com.example.andriod_app.ui.language

enum class AppLanguage(val label: String) {
    Chinese("中文"),
    English("English")
}

fun AppLanguage.text(zh: String, en: String): String {
    return if (this == AppLanguage.Chinese) zh else en
}

fun AppLanguage.bleStatus(status: String): String {
    if (this == AppLanguage.English) return status
    return when {
        status == "Not connected" -> "未连接"
        status == "Bluetooth permission not granted" -> "未授予蓝牙权限"
        status == "Bluetooth is OFF — enable it in Settings" -> "蓝牙已关闭，请在系统设置中开启"
        status == "BLE not available on this device" -> "此设备不支持低功耗蓝牙"
        status == "Scanning..." -> "正在扫描..."
        status == "Scan permission denied" -> "扫描权限被拒绝"
        status == "No devices found" -> "未发现设备"
        status == "Bad device address" -> "设备地址无效"
        status == "Connect permission denied" -> "连接权限被拒绝"
        status == "No saved device" -> "没有已保存设备"
        status == "Disconnected" -> "已断开"
        status == "Handshake received..." -> "已收到握手信息..."
        status == "Calibrating... Start Trial unlocks in 3s" -> "正在校准... 3 秒后可开始实验"
        status == "Calibrated - tap Start Trial" -> "校准完成，请点击开始实验"
        status == "Handshake complete - ready to start trial" -> "握手完成，可以开始实验"
        status == "Paused" -> "已暂停"
        status == "Resumed" -> "已继续"
        status == "FSR calibration complete" -> "FSR 校准完成"
        status == "Preset FSR thresholds sent" -> "预设 FSR 阈值已发送"
        status.startsWith("Found ") && status.endsWith(" device(s)") -> {
            val count = status.removePrefix("Found ").removeSuffix(" device(s)")
            "发现 $count 台设备"
        }
        status.startsWith("Scan failed (err ") -> {
            val code = status.removePrefix("Scan failed (err ").removeSuffix(")")
            "扫描失败（错误 $code）"
        }
        status.startsWith("Connecting to ") -> {
            val name = status.removePrefix("Connecting to ").removeSuffix("...")
            "正在连接 $name..."
        }
        status.startsWith("Connected to ") -> {
            val name = status.removePrefix("Connected to ")
            "已连接到 $name"
        }
        else -> status
    }
}

fun AppLanguage.saveStatus(status: String): String {
    if (this == AppLanguage.English) return status
    return when {
        status == "Not signed in - skipping cloud save" -> "未登录，已跳过云端保存"
        status == "No file to save" -> "没有可保存的文件"
        status == "Saving to cloud..." -> "正在保存到云端..."
        status == "Saved to cloud" -> "已保存到云端"
        status == "Discarded" -> "已丢弃"
        status.startsWith("Cloud save failed: ") -> {
            "云端保存失败：${status.removePrefix("Cloud save failed: ")}"
        }
        else -> status
    }
}

fun AppLanguage.jointName(name: String): String {
    if (this == AppLanguage.English) return name
    return when (name) {
        "Left Hip" -> "左髋"
        "Right Hip" -> "右髋"
        "Left Knee" -> "左膝"
        "Right Knee" -> "右膝"
        "Left Ankle" -> "左踝"
        "Right Ankle" -> "右踝"
        "Left Elbow" -> "左肘"
        "Right Elbow" -> "右肘"
        else -> name
    }
}
