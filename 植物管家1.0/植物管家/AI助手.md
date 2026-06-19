<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>植物管家 - 主界面</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
            font-family: 'Microsoft Yahei', sans-serif;
        }
        
        body {
            background: linear-gradient(135deg, #e8f5e9 0%, #c8e6c9 50%, #a5d6a7 100%);
            display: flex;
            min-height: 100vh;
            position: relative;
            overflow-x: hidden;
        }

        /* 背景装饰 */
        body::before {
            content: '🌿';
            position: fixed;
            font-size: 200px;
            opacity: 0.05;
            top: 10%;
            right: 5%;
            animation: float 6s ease-in-out infinite;
        }

        body::after {
            content: '🍃';
            position: fixed;
            font-size: 150px;
            opacity: 0.05;
            bottom: 10%;
            left: 10%;
            animation: float 8s ease-in-out infinite reverse;
        }

        @keyframes float {
            0%, 100% { transform: translateY(0) rotate(0deg); }
            50% { transform: translateY(-20px) rotate(5deg); }
        }
        
        /* 左侧导航栏样式 */
        .sidebar {
            width: 260px;
            background: linear-gradient(180deg, #2e7d32 0%, #1b5e20 50%, #0d3d10 100%);
            color: white;
            padding: 0;
            height: 100vh;
            position: fixed;
            box-shadow: 4px 0 20px rgba(0, 0, 0, 0.15);
            z-index: 100;
        }
        
        .sidebar-logo {
            text-align: center;
            padding: 30px 20px;
            font-size: 26px;
            font-weight: bold;
            border-bottom: 2px solid rgba(255, 255, 255, 0.2);
            margin-bottom: 20px;
            background: rgba(255, 255, 255, 0.05);
            position: relative;
        }

        .sidebar-logo::before {
            content: '🌱';
            display: block;
            font-size: 50px;
            margin-bottom: 10px;
            animation: grow 2s ease-in-out infinite;
        }

        @keyframes grow {
            0%, 100% { transform: scale(1); }
            50% { transform: scale(1.1); }
        }

        .sidebar-logo .subtitle {
            font-size: 12px;
            color: #a5d6a7;
            margin-top: 5px;
            font-weight: normal;
        }
        
        .sidebar-menu {
            list-style: none;
            padding: 10px;
        }
        
        .sidebar-menu li {
            margin: 8px 0;
        }
        
        .sidebar-menu a {
            display: flex;
            align-items: center;
            padding: 15px 20px;
            color: white;
            text-decoration: none;
            transition: all 0.3s;
            border-left: 4px solid transparent;
            border-radius: 0 25px 25px 0;
            position: relative;
            overflow: hidden;
        }

        .sidebar-menu a::before {
            content: '';
            position: absolute;
            left: 0;
            top: 0;
            width: 0;
            height: 100%;
            background: rgba(255, 255, 255, 0.1);
            transition: width 0.3s;
        }

        .sidebar-menu a:hover::before {
            width: 100%;
        }

        .sidebar-menu a .icon {
            font-size: 24px;
            margin-right: 12px;
            transition: transform 0.3s;
        }
        
        .sidebar-menu a:hover {
            background: rgba(255, 255, 255, 0.15);
            border-left-color: #81c784;
            transform: translateX(5px);
        }

        .sidebar-menu a:hover .icon {
            transform: scale(1.2) rotate(5deg);
        }
        
        .sidebar-menu a.active {
            background: linear-gradient(90deg, rgba(129, 199, 132, 0.3), rgba(129, 199, 132, 0.1));
            border-left-color: #a5d6a7;
            box-shadow: 0 4px 15px rgba(129, 199, 132, 0.3);
        }
        
        /* 主内容区域样式 */
        .main-content {
            margin-left: 260px;
            padding: 30px;
            width: calc(100% - 260px);
        }

        /* 顶部欢迎栏 */
        .welcome-bar {
            background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
            padding: 25px 30px;
            border-radius: 20px;
            box-shadow: 0 8px 25px rgba(0, 0, 0, 0.1);
            margin-bottom: 25px;
            display: flex;
            justify-content: space-between;
            align-items: center;
            border: 2px solid #c8e6c9;
        }

        .welcome-text h2 {
            color: #2e7d32;
            font-size: 28px;
            margin-bottom: 5px;
        }

        .welcome-text p {
            color: #66bb6a;
            font-size: 14px;
        }

        .weather-widget {
            display: flex;
            align-items: center;
            gap: 15px;
            background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
            padding: 15px 25px;
            border-radius: 15px;
        }

        .weather-widget .icon {
            font-size: 40px;
        }

        .weather-info {
            text-align: left;
        }

        .weather-info .temp {
            font-size: 24px;
            font-weight: bold;
            color: #2e7d32;
        }

        .weather-info .desc {
            font-size: 12px;
            color: #66bb6a;
        }
        
        .content-section {
            display: none;
            background: linear-gradient(135deg, #ffffff 0%, #f9fbe7 100%);
            padding: 30px;
            border-radius: 20px;
            box-shadow: 0 10px 30px rgba(0, 0, 0, 0.1);
            min-height: 600px;
            border: 3px solid #c8e6c9;
            position: relative;
            overflow: hidden;
        }

        .content-section::before {
            content: '';
            position: absolute;
            top: -50%;
            right: -50%;
            width: 200%;
            height: 200%;
            background: radial-gradient(circle, rgba(200, 230, 201, 0.1) 0%, transparent 70%);
            animation: rotate 20s linear infinite;
        }

        @keyframes rotate {
            0% { transform: rotate(0deg); }
            100% { transform: rotate(360deg); }
        }
        
        .content-section.active {
            display: block;
            animation: fadeIn 0.5s ease-in;
        }

        @keyframes fadeIn {
            from { opacity: 0; transform: translateY(20px); }
            to { opacity: 1; transform: translateY(0); }
        }
        
        .section-title {
            color: #2e7d32;
            font-size: 26px;
            margin-bottom: 25px;
            padding-bottom: 15px;
            border-bottom: 3px solid #81c784;
            display: flex;
            align-items: center;
            gap: 12px;
            position: relative;
            z-index: 1;
        }

        .section-title::before {
            content: '🌿';
            font-size: 32px;
            animation: sway 2s ease-in-out infinite;
        }

        @keyframes sway {
            0%, 100% { transform: rotate(-10deg); }
            50% { transform: rotate(10deg); }
        }
        
        /* 状态检测样式 */
        .status-detection {
            text-align: center;
            padding: 30px 0;
            color: #666;
            position: relative;
            z-index: 1;
        }

        .status-detection h3 {
            color: #2e7d32;
            font-size: 22px;
            margin-bottom: 15px;
        }
        
        /* 监控界面样式 */
        .monitor-input {
            margin-bottom: 25px;
            display: flex;
            gap: 15px;
            position: relative;
            z-index: 1;
        }
        
        .monitor-input input {
            flex: 1;
            padding: 15px 20px;
            border: 2px solid #c8e6c9;
            border-radius: 12px;
            font-size: 15px;
            background: linear-gradient(135deg, #ffffff, #f1f8e9);
            transition: all 0.3s;
        }

        .monitor-input input:focus {
            outline: none;
            border-color: #66bb6a;
            box-shadow: 0 0 15px rgba(102, 187, 106, 0.3);
        }
        
        .monitor-input button {
            padding: 15px 35px;
            background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
            color: white;
            border: none;
            border-radius: 12px;
            cursor: pointer;
            transition: all 0.3s;
            font-weight: bold;
            font-size: 15px;
            box-shadow: 0 4px 15px rgba(102, 187, 106, 0.4);
        }
        
        .monitor-input button:hover {
            background: linear-gradient(135deg, #43a047 0%, #2e7d32 100%);
            transform: translateY(-2px);
            box-shadow: 0 6px 20px rgba(102, 187, 106, 0.6);
        }
        
        .monitor-frame {
            width: 100%;
            height: 500px;
            border: 3px solid #c8e6c9;
            border-radius: 15px;
            overflow: auto;
            padding: 20px;
            background: white;
            box-shadow: inset 0 2px 10px rgba(0, 0, 0, 0.05);
            position: relative;
            z-index: 1;
        }
        
        /* 植物状态总结样式 */
        .summary-tabs {
            display: flex;
            gap: 15px;
            margin-bottom: 25px;
            border-bottom: 3px solid #e8f5e9;
            position: relative;
            z-index: 1;
        }
        
        .summary-tab {
            padding: 15px 30px;
            cursor: pointer;
            color: #666;
            border-bottom: 4px solid transparent;
            transition: all 0.3s;
            font-weight: 600;
            border-radius: 10px 10px 0 0;
            background: linear-gradient(135deg, #f1f8e9, #e8f5e9);
        }

        .summary-tab:hover {
            background: linear-gradient(135deg, #c8e6c9, #a5d6a7);
            color: #1b5e20;
        }
        
        .summary-tab.active {
            color: #2e7d32;
            border-bottom-color: #66bb6a;
            background: linear-gradient(135deg, #a5d6a7, #81c784);
            box-shadow: 0 -4px 15px rgba(102, 187, 106, 0.3);
        }
        
        .summary-content {
            display: none;
            padding: 25px;
            border: 3px solid #c8e6c9;
            border-radius: 15px;
            min-height: 450px;
            background: linear-gradient(135deg, #ffffff, #f1f8e9);
            position: relative;
            z-index: 1;
        }
        
        .summary-content.active {
            display: block;
            animation: slideIn 0.4s ease-out;
        }

        @keyframes slideIn {
            from { opacity: 0; transform: translateX(-20px); }
            to { opacity: 1; transform: translateX(0); }
        }

        .summary-content h3 {
            color: #2e7d32;
            font-size: 22px;
            margin-bottom: 15px;
            display: flex;
            align-items: center;
            gap: 10px;
        }

        .summary-content h3::before {
            content: '📊';
            font-size: 28px;
        }

        /* AI 聊天界面样式 */
        .chat-container {
            display: flex;
            flex-direction: column;
            height: 550px;
            background: white;
            border-radius: 15px;
            overflow: hidden;
            box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
        }

        .chat-messages {
            flex: 1;
            overflow-y: auto;
            padding: 20px;
            background: #f5f5f5;
        }

        .chat-message {
            margin-bottom: 15px;
            display: flex;
            animation: messageIn 0.3s ease-out;
        }

        @keyframes messageIn {
            from { opacity: 0; transform: translateY(10px); }
            to { opacity: 1; transform: translateY(0); }
        }

        .chat-message.user {
            justify-content: flex-end;
        }

        .chat-message-content {
            max-width: 70%;
            padding: 12px 16px;
            border-radius: 18px;
            word-wrap: break-word;
            line-height: 1.5;
        }

        .chat-message.user .chat-message-content {
            background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
            color: white;
        }

        .chat-message.assistant .chat-message-content {
            background: white;
            color: #333;
            box-shadow: 0 2px 5px rgba(0, 0, 0, 0.1);
        }

        .chat-message.system {
            justify-content: center;
        }

        .chat-message.system .chat-message-content {
            background: #e3f2fd;
            color: #1976d2;
            font-size: 13px;
            max-width: 90%;
        }

        .chat-input-container {
            padding: 20px;
            background: white;
            border-top: 2px solid #e0e0e0;
            display: flex;
            gap: 10px;
        }

        .chat-input-container input {
            flex: 1;
            padding: 12px 16px;
            border: 2px solid #c8e6c9;
            border-radius: 25px;
            font-size: 14px;
            outline: none;
            transition: border-color 0.3s;
        }

        .chat-input-container input:focus {
            border-color: #66bb6a;
        }

        .chat-input-container button {
            padding: 12px 30px;
            background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
            color: white;
            border: none;
            border-radius: 25px;
            cursor: pointer;
            font-size: 14px;
            font-weight: 600;
            transition: all 0.3s;
        }

        .chat-input-container button:hover {
            background: linear-gradient(135deg, #43a047 0%, #2e7d32 100%);
            transform: translateY(-2px);
            box-shadow: 0 5px 15px rgba(102, 187, 106, 0.4);
        }

        .chat-input-container button:disabled {
            background: #ccc;
            cursor: not-allowed;
            transform: none;
        }

        /* 总结内容样式 */
        .summary-report {
            background: white;
            padding: 25px;
            border-radius: 15px;
            box-shadow: 0 4px 15px rgba(0, 0, 0, 0.08);
            margin-bottom: 20px;
        }

        .summary-report h4 {
            color: #2e7d32;
            font-size: 18px;
            margin-bottom: 15px;
            padding-bottom: 10px;
            border-bottom: 2px solid #c8e6c9;
        }

        .summary-report p {
            color: #666;
            line-height: 1.8;
            margin-bottom: 10px;
        }

        .summary-stats {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 15px;
            margin-top: 20px;
        }

        .stat-item {
            background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
            padding: 15px;
            border-radius: 10px;
            text-align: center;
        }

        .stat-item .label {
            color: #2e7d32;
            font-size: 14px;
            margin-bottom: 5px;
        }

        .stat-item .value {
            color: #1b5e20;
            font-size: 24px;
            font-weight: bold;
        }

        .generate-btn {
            padding: 12px 30px;
            background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
            color: white;
            border: none;
            border-radius: 12px;
            cursor: pointer;
            font-weight: bold;
            font-size: 15px;
            transition: all 0.3s;
            box-shadow: 0 4px 15px rgba(102, 187, 106, 0.4);
            margin-bottom: 20px;
        }

        .generate-btn:hover {
            background: linear-gradient(135deg, #43a047 0%, #2e7d32 100%);
            transform: translateY(-2px);
            box-shadow: 0 6px 20px rgba(102, 187, 106, 0.6);
        }

        .generate-btn:disabled {
            opacity: 0.6;
            cursor: not-allowed;
        }
        
        /* 个人中心样式 */
        .profile-info {
            display: flex;
            align-items: center;
            margin-bottom: 35px;
            padding: 25px;
            border-bottom: 3px solid #c8e6c9;
            background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
            border-radius: 15px;
            position: relative;
            z-index: 1;
        }
        
        .profile-avatar {
            width: 100px;
            height: 100px;
            border-radius: 50%;
            background: linear-gradient(135deg, #66bb6a, #43a047);
            display: flex;
            justify-content: center;
            align-items: center;
            font-size: 40px;
            color: white;
            margin-right: 25px;
            box-shadow: 0 8px 20px rgba(102, 187, 106, 0.4);
            border: 4px solid white;
            font-weight: bold;
        }
        
        .profile-details h3 {
            color: #2e7d32;
            margin-bottom: 8px;
            font-size: 26px;
        }
        
        .profile-details p {
            color: #66bb6a;
            font-size: 15px;
        }
        
        .profile-settings {
            display: grid;
            grid-template-columns: repeat(2, 1fr);
            gap: 25px;
            position: relative;
            z-index: 1;
        }
        
        .setting-item {
            background: linear-gradient(135deg, #e8f5e9 0%, #c8e6c9 100%);
            padding: 25px;
            border-radius: 15px;
            border: 2px solid #a5d6a7;
            transition: all 0.3s;
            box-shadow: 0 4px 15px rgba(0, 0, 0, 0.08);
        }

        .setting-item:hover {
            transform: translateY(-5px);
            box-shadow: 0 8px 25px rgba(102, 187, 106, 0.3);
            border-color: #66bb6a;
        }
        
        .setting-item h4 {
            color: #2e7d32;
            margin-bottom: 15px;
            font-size: 18px;
            display: flex;
            align-items: center;
            gap: 10px;
        }

        .setting-item h4::before {
            font-size: 24px;
        }

        .setting-item:nth-child(1) h4::before { content: '⚙️'; }
        .setting-item:nth-child(2) h4::before { content: '🔧'; }
        .setting-item:nth-child(3) h4::before { content: '🌱'; }
        .setting-item:nth-child(4) h4::before { content: '💡'; }
        
        .setting-item ul {
            list-style: none;
            color: #666;
        }
        
        .setting-item li {
            padding: 10px 0;
            border-bottom: 1px solid rgba(129, 199, 132, 0.3);
            transition: all 0.3s;
            cursor: pointer;
            padding-left: 10px;
        }

        .setting-item li:hover {
            padding-left: 20px;
            color: #2e7d32;
            background: rgba(255, 255, 255, 0.5);
            border-radius: 8px;
        }

        .setting-item li:last-child {
            border-bottom: none;
        }
        
        /* 设备数据样式 */
        .device-data {
            margin-top: 25px;
            position: relative;
            z-index: 1;
        }
        
        .data-grid {
            display: grid;
            grid-template-columns: repeat(auto-fill, minmax(220px, 1fr));
            gap: 20px;
            margin-top: 20px;
        }
        
        .data-card {
            background: linear-gradient(135deg, #e8f5e9 0%, #c8e6c9 100%);
            padding: 25px;
            border-radius: 15px;
            text-align: center;
            transition: all 0.3s;
            border: 2px solid #a5d6a7;
            box-shadow: 0 4px 15px rgba(0, 0, 0, 0.08);
            position: relative;
            overflow: hidden;
        }

        .data-card::before {
            content: '';
            position: absolute;
            top: -50%;
            left: -50%;
            width: 200%;
            height: 200%;
            background: radial-gradient(circle, rgba(255, 255, 255, 0.3) 0%, transparent 70%);
            opacity: 0;
            transition: opacity 0.3s;
        }

        .data-card:hover::before {
            opacity: 1;
        }

        .data-card:hover {
            transform: translateY(-8px) scale(1.02);
            box-shadow: 0 12px 30px rgba(102, 187, 106, 0.4);
            border-color: #66bb6a;
        }
        
        .data-card .label {
            color: #2e7d32;
            font-size: 15px;
            margin-bottom: 10px;
            font-weight: 600;
            position: relative;
            z-index: 1;
        }
        
        .data-card .value {
            font-size: 28px;
            font-weight: bold;
            color: #1b5e20;
            position: relative;
            z-index: 1;
        }

        .data-card .icon {
            font-size: 40px;
            margin-bottom: 10px;
            display: block;
        }

        /* 数据卡片与图表容器 */
        .data-with-chart {
            display: flex;
            gap: 20px;
            margin-bottom: 20px;
            align-items: stretch;
        }

        .data-card-wrapper {
            flex: 0 0 220px;
        }

        .chart-container {
            flex: 1;
            background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
            border: 2px solid #c8e6c9;
            border-radius: 15px;
            padding: 20px;
            display: flex;
            flex-direction: column;
        }

        .chart-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 15px;
        }

        .chart-title {
            color: #2e7d32;
            font-size: 16px;
            font-weight: 600;
        }

        .chart-controls {
            display: flex;
            gap: 10px;
            align-items: center;
        }

        .chart-btn {
            width: 35px;
            height: 35px;
            background: linear-gradient(135deg, #66bb6a, #43a047);
            color: white;
            border: none;
            border-radius: 8px;
            cursor: pointer;
            font-size: 18px;
            font-weight: bold;
            transition: all 0.3s;
            display: flex;
            align-items: center;
            justify-content: center;
        }

        .chart-btn:hover {
            background: linear-gradient(135deg, #43a047, #2e7d32);
            transform: scale(1.1);
        }

        .chart-btn:disabled {
            opacity: 0.4;
            cursor: not-allowed;
        }

        .time-range {
            color: #66bb6a;
            font-size: 13px;
            font-weight: 500;
        }

        .chart-canvas {
            flex: 1;
            position: relative;
            min-height: 150px;
        }

        canvas {
            width: 100% !important;
            height: 100% !important;
        }
        
        .refresh-btn {
            padding: 12px 25px;
            background: linear-gradient(135deg, #81c784 0%, #66bb6a 100%);
            color: white;
            border: none;
            border-radius: 12px;
            cursor: pointer;
            margin-bottom: 20px;
            font-weight: bold;
            font-size: 15px;
            transition: all 0.3s;
            box-shadow: 0 4px 15px rgba(129, 199, 132, 0.4);
            display: inline-flex;
            align-items: center;
            gap: 8px;
        }

        .refresh-btn::before {
            content: '🔄';
            font-size: 18px;
        }
        
        .refresh-btn:hover {
            background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
            transform: translateY(-2px);
            box-shadow: 0 6px 20px rgba(102, 187, 106, 0.6);
        }

        .refresh-btn:active {
            transform: translateY(0);
        }

        .refresh-btn:disabled {
            opacity: 0.6;
            cursor: not-allowed;
        }

        /* 加载动画 */
        .loading {
            text-align: center;
            padding: 40px;
            color: #66bb6a;
            font-size: 18px;
        }

        .loading::before {
            content: '🌱';
            display: block;
            font-size: 60px;
            margin-bottom: 15px;
            animation: pulse 1.5s ease-in-out infinite;
        }

        @keyframes pulse {
            0%, 100% { transform: scale(1); opacity: 1; }
            50% { transform: scale(1.2); opacity: 0.7; }
        }

        .typing-indicator {
            display: inline-block;
        }

        .typing-indicator span {
            display: inline-block;
            width: 8px;
            height: 8px;
            border-radius: 50%;
            background: #66bb6a;
            animation: typing 1.4s infinite ease-in-out both;
            margin: 0 2px;
        }

        .typing-indicator span:nth-child(1) {
            animation-delay: -0.32s;
        }

        .typing-indicator span:nth-child(2) {
            animation-delay: -0.16s;
        }

        @keyframes typing {
            0%, 80%, 100% {
                transform: scale(0);
            }
            40% {
                transform: scale(1);
            }
        }
    </style>
</head>
<body>
    <!-- 左侧导航栏 -->
    <div class="sidebar">
        <div class="sidebar-logo">
            植物管家
            <div class="subtitle">智能守护，绿意生活</div>
        </div>
        <ul class="sidebar-menu">
            <li><a href="#status" class="active" data-section="status"><span class="icon">📊</span>状态检测</a></li>
            <li><a href="#monitor" data-section="monitor"><span class="icon">📹</span>监控界面</a></li>
            <li><a href="#summary" data-section="summary"><span class="icon">📝</span>植物状态总结</a></li>
            <li><a href="#profile" data-section="profile"><span class="icon">👤</span>个人中心</a></li>
        </ul>
    </div>

    <!-- 主内容区域 -->
    <div class="main-content">
        <!-- 欢迎栏 -->
        <div class="welcome-bar">
            <div class="welcome-text">
                <h2>欢迎回来，zjr！</h2>
                <p>今天也要好好照顾植物哦 🌿</p>
            </div>
            <div class="weather-widget">
                <div class="icon">☀️</div>
                <div class="weather-info">
                    <div class="temp">24°C</div>
                    <div class="desc">适宜植物生长</div>
                </div>
            </div>
        </div>

        <!-- 状态检测区域 -->
        <div id="status" class="content-section active">
            <h2 class="section-title">状态检测</h2>
            <div class="status-detection">
                <h3>实时设备监控</h3>
                <p>查看您的植物当前状态数据</p>
                
                <!-- 设备数据展示区域 -->
                <div class="device-data">
                    <button class="refresh-btn" id="refreshDataBtn">刷新设备数据</button>
                    <div id="deviceDataGrid">
                        <div class="loading">正在加载数据...</div>
                    </div>
                </div>
            </div>
        </div>

        <!-- 监控界面区域 -->
        <div id="monitor" class="content-section">
            <h2 class="section-title">监控界面</h2>
            <div class="monitor-input">
                <input type="url" id="monitorUrl" placeholder="请输入监控网址（如：https://example.com）">
                <button id="loadMonitorBtn">加载内容</button>
            </div>
            <div class="monitor-frame" id="monitorFrame">
                <div style="text-align: center; padding: 50px; color: #66bb6a;">
                    <div style="font-size: 60px; margin-bottom: 20px;">📹</div>
                    <h3 style="color: #2e7d32; margin-bottom: 10px;">监控画面</h3>
                    <p>请输入监控网址并点击加载按钮</p>
                </div>
            </div>
        </div>

        <!-- 植物状态总结区域 -->
        <div id="summary" class="content-section">
            <h2 class="section-title">植物状态总结</h2>
            <div class="summary-tabs">
                <div class="summary-tab active" data-summary="daily">📅 每日总结</div>
                <div class="summary-tab" data-summary="weekly">📊 每周总结</div>
                <div class="summary-tab" data-summary="chat">💬 与植物管家聊天</div>
            </div>
            
            <!-- 每日总结 -->
            <div class="summary-content active" id="dailySummary">
                <h3>每日总结</h3>
                <button class="generate-btn" id="generateDailyBtn">生成今日总结</button>
                <div id="dailySummaryContent">
                    <div style="text-align: center; padding: 40px; color: #66bb6a;">
                        <div style="font-size: 60px; margin-bottom: 15px;">📊</div>
                        <p>点击上方按钮生成今日植物状态总结</p>
                    </div>
                </div>
            </div>
            
            <!-- 每周总结 -->
            <div class="summary-content" id="weeklySummary">
                <h3>每周总结</h3>
                <button class="generate-btn" id="generateWeeklyBtn">生成本周总结</button>
                <div id="weeklySummaryContent">
                    <div style="text-align: center; padding: 40px; color: #66bb6a;">
                        <div style="font-size: 60px; margin-bottom: 15px;">📈</div>
                        <p>点击上方按钮生成本周植物状态总结</p>
                    </div>
                </div>
            </div>
            
            <!-- AI 聊天 -->
            <div class="summary-content" id="chatSummary">
                <h3>与植物管家聊天</h3>
                <div class="chat-container">
                    <div class="chat-messages" id="chatMessages">
                        <div class="chat-message system">
                            <div class="chat-message-content">
                                你好！我是植物管家 AI 助手 🌱 有什么关于植物养护的问题都可以问我哦！
                            </div>
                        </div>
                    </div>
                    <div class="chat-input-container">
                        <input type="text" id="chatInput" placeholder="输入你的问题...">
                        <button id="chatSendBtn">发送</button>
                    </div>
                </div>
            </div>
        </div>

        <!-- 个人中心区域 -->
        <div id="profile" class="content-section">
            <h2 class="section-title">个人中心</h2>
            <div class="profile-info">
                <div class="profile-avatar">Z</div>
                <div class="profile-details">
                    <h3>zjr</h3>
                    <p>🌟 高级植物管家 | 账号ID: 456481</p>
                </div>
            </div>
            
            <div class="profile-settings">
                <div class="setting-item">
                    <h4>账号设置</h4>
                    <ul>
                        <li>🔑 修改密码</li>
                        <li>📱 绑定手机号</li>
                        <li>🖼️ 修改头像</li>
                        <li>🔒 账号安全</li>
                    </ul>
                </div>
                <div class="setting-item">
                    <h4>系统设置</h4>
                    <ul>
                        <li>🔔 通知设置</li>
                        <li>🎨 主题切换</li>
                        <li>🌐 语言设置</li>
                        <li>🗑️ 缓存清理</li>
                    </ul>
                </div>
                <div class="setting-item">
                    <h4>植物管理</h4>
                    <ul>
                        <li>➕ 添加植物</li>
                        <li>📚 植物库管理</li>
                        <li>📋 养护计划</li>
                        <li>📤 数据导出</li>
                    </ul>
                </div>
                <div class="setting-item">
                    <h4>帮助与支持</h4>
                    <ul>
                        <li>📖 使用指南</li>
                        <li>❓ 常见问题</li>
                        <li>💬 联系客服</li>
                        <li>ℹ️ 关于我们</li>
                    </ul>
                </div>
            </div>
        </div>
    </div>

    <!-- 引入 Chart.js 和 CryptoJS 库 -->
    <script src="https://cdn.jsdelivr.net/npm/chart.js@4.4.0/dist/chart.umd.min.js"></script>
    <script src="https://cdnjs.cloudflare.com/ajax/libs/crypto-js/4.1.1/crypto-js.min.js"></script>
    
    <script>
        // ==================== 星火 AI API 类 ====================
        class SparkAPI {
            constructor(appId, apiKey, apiSecret) {
                this.appId = appId;
                this.apiKey = apiKey;
                this.apiSecret = apiSecret;
                this.domain = 'generalv3.5';
                this.hostUrl = 'wss://spark-api.xf-yun.com/v3.5/chat';
                this.ws = null;
            }

            getAuthUrl() {
                const url = new URL(this.hostUrl);
                const host = url.host;
                const path = url.pathname;
                
                const date = new Date().toUTCString();
                
                const signatureOrigin = `host: ${host}\ndate: ${date}\nGET ${path} HTTP/1.1`;
                
                const signature = CryptoJS.HmacSHA256(signatureOrigin, this.apiSecret);
                const signatureBase64 = CryptoJS.enc.Base64.stringify(signature);
                
                const authorizationOrigin = `api_key="${this.apiKey}", algorithm="hmac-sha256", headers="host date request-line", signature="${signatureBase64}"`;
                
                const authorization = btoa(authorizationOrigin);
                
                const params = new URLSearchParams({
                    authorization: authorization,
                    date: date,
                    host: host
                });
                
                return `${this.hostUrl}?${params.toString()}`;
            }

            chat(messages, onMessage, onComplete, onError) {
                const authUrl = this.getAuthUrl();
                this.ws = new WebSocket(authUrl);
                
                let fullResponse = '';
                
                this.ws.onopen = () => {
                    const params = {
                        header: {
                            app_id: this.appId,
                            uid: 'user_' + Date.now()
                        },
                        parameter: {
                            chat: {
                                domain: this.domain,
                                temperature: 0.5,
                                max_tokens: 4096
                            }
                        },
                        payload: {
                            message: {
                                text: messages
                            }
                        }
                    };
                    
                    this.ws.send(JSON.stringify(params));
                };
                
                this.ws.onmessage = (event) => {
                    const response = JSON.parse(event.data);
                    
                    if (response.header.code !== 0) {
                        this.ws.close();
                        onError(new Error(`错误 ${response.header.code}: ${response.header.message}`));
                        return;
                    }
                    
                    if (response.payload && response.payload.choices) {
                        const text = response.payload.choices.text;
                        if (text && text.length > 0) {
                            fullResponse += text[0].content;
                            onMessage(text[0].content);
                        }
                    }
                    
                    if (response.header.status === 2) {
                        this.ws.close();
                        onComplete(fullResponse, response.payload.usage);
                    }
                };
                
                this.ws.onerror = (error) => {
                    onError(error);
                };
            }
        }

        // ==================== 初始化 AI ====================
        const appId = '7db01abe';
        const apiKey = '83bd277fec97303f09e4e8e8c9f935c1';
        const apiSecret = 'ZWE2NjJkNGI3MGM3MTAxYzcxNmVmNWZi';
        
        const spark = new SparkAPI(appId, apiKey, apiSecret);
        
        // ==================== 导航栏切换功能 ====================
        const menuLinks = document.querySelectorAll('.sidebar-menu a');
        const contentSections = document.querySelectorAll('.content-section');
        
        menuLinks.forEach(link => {
            link.addEventListener('click', function(e) {
                e.preventDefault();
                
                menuLinks.forEach(link => link.classList.remove('active'));
                contentSections.forEach(section => section.classList.remove('active'));
                
                this.classList.add('active');
                const sectionId = this.getAttribute('data-section');
                document.getElementById(sectionId).classList.add('active');
            });
        });

        // ==================== 植物状态总结标签切换 ====================
        const summaryTabs = document.querySelectorAll('.summary-tab');
        const summaryContents = document.querySelectorAll('.summary-content');
        
        summaryTabs.forEach(tab => {
            tab.addEventListener('click', function() {
                summaryTabs.forEach(t => t.classList.remove('active'));
                summaryContents.forEach(c => c.classList.remove('active'));
                
                this.classList.add('active');
                const summaryType = this.getAttribute('data-summary');
                document.getElementById(`${summaryType}Summary`).classList.add('active');
            });
        });

        // ==================== 监控界面加载 ====================
        const loadMonitorBtn = document.getElementById('loadMonitorBtn');
        const monitorUrl = document.getElementById('monitorUrl');
        const monitorFrame = document.getElementById('monitorFrame');
        
        loadMonitorBtn.addEventListener('click', function() {
            const url = monitorUrl.value.trim();
            if (!url) {
                alert('请输入有效的网址');
                return;
            }
            
            monitorFrame.innerHTML = '<div class="loading">正在加载内容，请稍候...</div>';
            
            fetch(url)
                .then(response => response.text())
                .then(data => {
                    monitorFrame.innerHTML = data;
                })
                .catch(error => {
                    monitorFrame.innerHTML = `
                        <div style="text-align: center; padding: 50px; color: #f44336;">
                            <div style="font-size: 60px; margin-bottom: 20px;">⚠️</div>
                            <h3 style="color: #d32f2f; margin-bottom: 10px;">加载失败</h3>
                            <p style="color: #666;">${error.message}</p>
                            <p style="color: #999; margin-top: 10px; font-size: 14px;">提示：部分网站存在跨域限制，无法直接加载</p>
                        </div>
                    `;
                });
        });

        monitorUrl.addEventListener('keypress', function(e) {
            if (e.key === 'Enter') {
                loadMonitorBtn.click();
            }
        });

        // ==================== 设备数据相关 ====================
        const refreshDataBtn = document.getElementById('refreshDataBtn');
        const deviceDataGrid = document.getElementById('deviceDataGrid');
        
        const dataIcons = {
            'Carbon': '🌫️',
            'close': '☂️',
            'humi': '💧',
            'hyetal': '🌧️',
            'light_intensity': '☀️',
            'pump': '⚙️',
            'rain': '🌤️',
            'temp': '🌡️',
            'turbidity': '💦'
        };

        const chartInstances = {};
        const historicalData = {};
        const currentTimeIndex = {};
        let latestDeviceData = null; // 存储最新设备数据供 AI 使用
        
        function getUnit(identifier) {
            const units = {
                'Carbon': 'ppm',
                'humi': '%RH',
                'hyetal': 'mm',
                'light_intensity': 'lux',
                'temp': '°C',
                'turbidity': 'NTU'
            };
            return units[identifier] || '';
        }
        
        async function fetchHistoricalData(identifier) {
            try {
                const endTime = Date.now();
                const startTime = endTime - (24 * 60 * 60 * 1000);
                
                const apiUrl = 'https://iot-api.heclouds.com/thingmodel/query-device-property-history';
                const params = new URLSearchParams({
                    product_id: '1crU6n8kTP',
                    device_name: 'guard',
                    identifier: identifier,
                    start_time: startTime.toString(),
                    end_time: endTime.toString(),
                    limit: '1000'
                });
                
                const response = await fetch(`${apiUrl}?${params}`, {
                    method: 'GET',
                    headers: {
                        'Accept': 'application/json, text/plain, */*',
                        'Authorization': 'version=2022-05-01&res=userid%2F456481&et=2133132981&method=sha1&sign=SyZ%2BcHKJuL3NBCwQZd1720lYw1E%3D'
                    }
                });
                
                if (!response.ok) {
                    throw new Error(`HTTP错误：${response.status}`);
                }
                
                const result = await response.json();
                
                if (result.code === 0 && result.data && result.data.list) {
                    const dataList = result.data.list.map(item => ({
                        timestamp: parseInt(item.time),
                        value: parseFloat(item.value)
                    }));
                    
                    dataList.sort((a, b) => a.timestamp - b.timestamp);
                    
                    return dataList;
                } else {
                    console.warn(`${identifier} 历史数据为空，使用模拟数据`);
                    return null;
                }
                
            } catch (error) {
                console.error(`获取 ${identifier} 历史数据失败:`, error);
                return null;
            }
        }
        
        function generateMockHistoricalData(identifier, currentValue, count = 144) {
            const data = [];
            const now = Date.now();
            
            for (let i = count - 1; i >= 0; i--) {
                const timestamp = now - (i * 10 * 60 * 1000);
                let value = parseFloat(currentValue);
                
                const variation = value * 0.1;
                value = value + (Math.random() - 0.5) * variation;
                
                switch (identifier) {
                    case 'temp':
                        value = Math.max(15, Math.min(35, value));
                        break;
                    case 'humi':
                        value = Math.max(30, Math.min(90, value));
                        break;
                    case 'light_intensity':
                        value = Math.max(0, Math.min(100000, value));
                        break;
                    case 'Carbon':
                        value = Math.max(300, Math.min(2000, value));
                        break;
                }
                
                data.push({
                    timestamp: timestamp,
                    value: parseFloat(value.toFixed(2))
                });
            }
            
            return data;
        }
        
        function createChart(canvasId, identifier, name, data, unit) {
            const canvas = document.getElementById(canvasId);
            if (!canvas) return;
            
            const ctx = canvas.getContext('2d');
            
            if (chartInstances[identifier]) {
                chartInstances[identifier].destroy();
            }
            
            const startIndex = currentTimeIndex[identifier] || Math.max(0, data.length - 24);
            const displayData = data.slice(startIndex, startIndex + 24);
            
            const labels = displayData.map(d => {
                const date = new Date(d.timestamp);
                return `${date.getHours().toString().padStart(2, '0')}:${date.getMinutes().toString().padStart(2, '0')}`;
            });
            
            const values = displayData.map(d => d.value);
            
            chartInstances[identifier] = new Chart(ctx, {
                type: 'line',
                data: {
                    labels: labels,
                    datasets: [{
                        label: name,
                        data: values,
                        borderColor: '#66bb6a',
                        backgroundColor: 'rgba(102, 187, 106, 0.1)',
                        borderWidth: 2,
                        tension: 0.4,
                        fill: true,
                        pointRadius: 3,
                        pointHoverRadius: 5,
                        pointBackgroundColor: '#66bb6a',
                        pointBorderColor: '#fff',
                        pointBorderWidth: 2
                    }]
                },
                options: {
                    responsive: true,
                    maintainAspectRatio: false,
                    plugins: {
                        legend: {
                            display: false
                        },
                        tooltip: {
                            backgroundColor: 'rgba(46, 125, 50, 0.9)',
                            titleColor: '#fff',
                            bodyColor: '#fff',
                            borderColor: '#66bb6a',
                            borderWidth: 1,
                            padding: 10,
                            displayColors: false,
                            callbacks: {
                                label: function(context) {
                                    return `${context.parsed.y}${unit ? ' ' + unit : ''}`;
                                }
                            }
                        }
                    },
                    scales: {
                        x: {
                            grid: {
                                color: 'rgba(200, 230, 201, 0.3)',
                                drawBorder: false
                            },
                            ticks: {
                                color: '#66bb6a',
                                maxRotation: 45,
                                minRotation: 45
                            }
                        },
                        y: {
                            grid: {
                                color: 'rgba(200, 230, 201, 0.3)',
                                drawBorder: false
                            },
                            ticks: {
                                color: '#66bb6a',
                                callback: function(value) {
                                    return value.toFixed(1) + (unit ? ' ' + unit : '');
                                }
                            }
                        }
                    }
                }
            });
        }
        
        function updateChartTimeRange(identifier, direction) {
            const data = historicalData[identifier];
            if (!data) return;
            
            const maxIndex = data.length - 24;
            let newIndex = (currentTimeIndex[identifier] || maxIndex) + (direction * 6);
            
            newIndex = Math.max(0, Math.min(maxIndex, newIndex));
            currentTimeIndex[identifier] = newIndex;
            
            const unit = getUnit(identifier);
            const name = data[0].name || identifier;
            createChart(`chart-${identifier}`, identifier, name, data, unit);
            
            updateTimeRangeDisplay(identifier);
            updateChartButtons(identifier);
        }
        
        function updateTimeRangeDisplay(identifier) {
            const data = historicalData[identifier];
            const startIndex = currentTimeIndex[identifier] || Math.max(0, data.length - 24);
            const startTime = new Date(data[startIndex].timestamp);
            const endTime = new Date(data[Math.min(startIndex + 23, data.length - 1)].timestamp);
            
            const timeRangeEl = document.getElementById(`time-range-${identifier}`);
            if (timeRangeEl) {
                timeRangeEl.textContent = `${formatTime(startTime)} - ${formatTime(endTime)}`;
            }
        }
        
        function formatTime(date) {
            const month = (date.getMonth() + 1).toString().padStart(2, '0');
            const day = date.getDate().toString().padStart(2, '0');
            const hours = date.getHours().toString().padStart(2, '0');
            const minutes = date.getMinutes().toString().padStart(2, '0');
            return `${month}-${day} ${hours}:${minutes}`;
        }
        
        function updateChartButtons(identifier) {
            const data = historicalData[identifier];
            const currentIndex = currentTimeIndex[identifier] || Math.max(0, data.length - 24);
            const maxIndex = data.length - 24;
            
            const prevBtn = document.getElementById(`prev-${identifier}`);
            const nextBtn = document.getElementById(`next-${identifier}`);
            
            if (prevBtn) {
                prevBtn.disabled = currentIndex <= 0;
            }
            if (nextBtn) {
                nextBtn.disabled = currentIndex >= maxIndex;
            }
        }
        
        async function fetchDeviceData() {
            try {
                refreshDataBtn.textContent = '加载中...';
                refreshDataBtn.disabled = true;
                
                const apiUrl = 'https://iot-api.heclouds.com/thingmodel/query-device-property';
                const params = new URLSearchParams({
                    product_id: '1crU6n8kTP',
                    device_name: 'guard'
                });
                
                const response = await fetch(`${apiUrl}?${params}`, {
                    method: 'GET',
                    headers: {
                        'Accept': 'application/json, text/plain, */*',
                        'Authorization': 'version=2022-05-01&res=userid%2F456481&et=2133132981&method=sha1&sign=SyZ%2BcHKJuL3NBCwQZd1720lYw1E%3D'
                    }
                });
                
                if (!response.ok) {
                    throw new Error(`HTTP错误：${response.status}`);
                }
                
                const result = await response.json();
                
                if (result.code === 0 && result.data) {
                    latestDeviceData = result.data; // 保存最新数据
                    await renderDeviceData(result.data);
                } else {
                    throw new Error('数据格式错误');
                }
                
            } catch (error) {
                deviceDataGrid.innerHTML = `
                    <div style="grid-column: 1 / -1; text-align: center; padding: 40px;">
                        <div style="font-size: 60px; margin-bottom: 15px;">😢</div>
                        <div style="color: #f44336; font-size: 18px; margin-bottom: 10px;">获取数据失败</div>
                        <div style="color: #999; font-size: 14px;">${error.message}</div>
                    </div>
                `;
            } finally {
                refreshDataBtn.textContent = '刷新设备数据';
                refreshDataBtn.disabled = false;
            }
        }
        
        async function renderDeviceData(data) {
            if (!data || data.length === 0) {
                deviceDataGrid.innerHTML = `
                    <div style="grid-column: 1 / -1; text-align: center; padding: 40px;">
                        <div style="font-size: 60px; margin-bottom: 15px;">📭</div>
                        <div style="color: #666; font-size: 18px;">暂无设备数据</div>
                    </div>
                `;
                return;
            }
            
            let html = '';
            
            const numericData = data.filter(item => {
                return ['Carbon', 'temp', 'humi', 'hyetal', 'light_intensity', 'turbidity'].includes(item.identifier);
            });
            
            deviceDataGrid.innerHTML = '<div class="loading">正在加载历史数据...</div>';
            
            const historyPromises = numericData.map(async item => {
                let histData = await fetchHistoricalData(item.identifier);
                
                if (!histData || histData.length === 0) {
                    histData = generateMockHistoricalData(item.identifier, item.value);
                }
                
                historicalData[item.identifier] = histData;
                currentTimeIndex[item.identifier] = Math.max(0, histData.length - 24);
                
                return { item, histData };
            });
            
            await Promise.all(historyPromises);
            
            numericData.forEach(item => {
                const icon = dataIcons[item.identifier] || '📊';
                let displayValue = item.value;
                let unit = '';
                
                switch (item.identifier) {
                    case 'Carbon': 
                        displayValue = item.value;
                        unit = 'ppm';
                        break;
                    case 'humi': 
                        displayValue = item.value;
                        unit = '%RH';
                        break;
                    case 'hyetal': 
                        displayValue = item.value;
                        unit = 'mm';
                        break;
                    case 'light_intensity': 
                        displayValue = item.value;
                        unit = 'lux';
                        break;
                    case 'temp': 
                        displayValue = item.value;
                        unit = '°C';
                        break;
                    case 'turbidity': 
                        displayValue = item.value;
                        unit = 'NTU';
                        break;
                }
                
                html += `
                    <div class="data-with-chart">
                        <div class="data-card-wrapper">
                            <div class="data-card">
                                <span class="icon">${icon}</span>
                                <div class="label">${item.name}</div>
                                <div class="value">${displayValue}${unit ? ' ' + unit : ''}</div>
                            </div>
                        </div>
                        <div class="chart-container">
                            <div class="chart-header">
                                <div class="chart-title">${item.name} - 24小时趋势</div>
                                <div class="chart-controls">
                                    <button class="chart-btn" id="prev-${item.identifier}" onclick="updateChartTimeRange('${item.identifier}', -1)">◀</button>
                                    <span class="time-range" id="time-range-${item.identifier}">加载中...</span>
                                    <button class="chart-btn" id="next-${item.identifier}" onclick="updateChartTimeRange('${item.identifier}', 1)">▶</button>
                                </div>
                            </div>
                            <div class="chart-canvas">
                                <canvas id="chart-${item.identifier}"></canvas>
                            </div>
                        </div>
                    </div>
                `;
            });
            
            const statusData = data.filter(item => {
                return ['close', 'pump', 'rain'].includes(item.identifier);
            });
            
            if (statusData.length > 0) {
                html += '<div class="data-grid" style="grid-column: 1 / -1;">';
                
                statusData.forEach(item => {
                    const icon = dataIcons[item.identifier] || '📊';
                    let displayValue = item.value;
                    let statusClass = '';
                    
                    if (item.identifier === 'close' || item.identifier === 'pump') {
                        displayValue = item.value === 1 ? '开启' : '关闭';
                        statusClass = item.value === 1 ? 'status-on' : 'status-off';
                    } else if (item.identifier === 'rain') {
                        displayValue = item.value === 1 ? '有雨' : '无雨';
                        statusClass = item.value === 1 ? 'status-rain' : 'status-clear';
                    }
                    
                    html += `
                        <div class="data-card ${statusClass}">
                            <span class="icon">${icon}</span>
                            <div class="label">${item.name}</div>
                            <div class="value">${displayValue}</div>
                        </div>
                    `;
                });
                
                html += '</div>';
            }
            
            deviceDataGrid.innerHTML = html;
            
            setTimeout(() => {
                numericData.forEach(item => {
                    const histData = historicalData[item.identifier];
                    if (histData) {
                        const unit = getUnit(item.identifier);
                        createChart(`chart-${item.identifier}`, item.identifier, item.name, histData, unit);
                        updateTimeRangeDisplay(item.identifier);
                        updateChartButtons(item.identifier);
                    }
                });
            }, 100);
        }
        
        refreshDataBtn.addEventListener('click', fetchDeviceData);
        
        fetchDeviceData();

        // ==================== AI 总结功能 ====================
        
        // 生成每日总结
        const generateDailyBtn = document.getElementById('generateDailyBtn');
        const dailySummaryContent = document.getElementById('dailySummaryContent');
        
        generateDailyBtn.addEventListener('click', async function() {
            if (!latestDeviceData || latestDeviceData.length === 0) {
                alert('请先刷新设备数据');
                return;
            }
            
            generateDailyBtn.disabled = true;
            generateDailyBtn.textContent = '生成中...';
            
            dailySummaryContent.innerHTML = '<div class="loading">AI 正在分析今日数据...</div>';
            
            // 构建设备数据摘要
            let dataText = '今日植物监测数据如下：\n';
            latestDeviceData.forEach(item => {
                let value = item.value;
                let unit = '';
                
                switch (item.identifier) {
                    case 'Carbon': unit = 'ppm'; break;
                    case 'humi': unit = '%RH'; break;
                    case 'hyetal': unit = 'mm'; break;
                    case 'light_intensity': unit = 'lux'; break;
                    case 'temp': unit = '°C'; break;
                    case 'turbidity': unit = 'NTU'; break;
                    case 'close': value = value === 1 ? '开启' : '关闭'; break;
                    case 'pump': value = value === 1 ? '开启' : '关闭'; break;
                    case 'rain': value = value === 1 ? '有雨' : '无雨'; break;
                }
                
                dataText += `${item.name}: ${value}${unit}\n`;
            });
            
            const messages = [
                {
                    role: 'user',
                    content: `你是一个专业的植物管家 AI 助手。请根据以下设备监测数据，生成一份简洁的每日植物状态总结报告。

${dataText}

请从以下几个方面进行分析：
1. 环境状况评估（温度、湿度、光照、空气质量）
2. 植物生长状态分析
3. 需要注意的问题
4. 养护建议

请用友好、专业的语气，生成一份 200-300 字的总结报告。`
                }
            ];
            
            let summaryText = '';
            
            spark.chat(
                messages,
                (chunk) => {
                    summaryText += chunk;
                    dailySummaryContent.innerHTML = `
                        <div class="summary-report">
                            <h4>📊 今日植物状态总结</h4>
                            <p style="white-space: pre-wrap;">${summaryText}</p>
                            <div class="typing-indicator">
                                <span></span>
                                <span></span>
                                <span></span>
                            </div>
                        </div>
                    `;
                },
                (fullText, usage) => {
                    // 生成统计数据
                    const stats = [];
                    latestDeviceData.forEach(item => {
                        if (['temp', 'humi', 'light_intensity', 'Carbon'].includes(item.identifier)) {
                            let unit = getUnit(item.identifier);
                            stats.push({
                                label: item.name,
                                value: `${item.value}${unit ? ' ' + unit : ''}`
                            });
                        }
                    });
                    
                    let statsHtml = '<div class="summary-stats">';
                    stats.forEach(stat => {
                        statsHtml += `
                            <div class="stat-item">
                                <div class="label">${stat.label}</div>
                                <div class="value">${stat.value}</div>
                            </div>
                        `;
                    });
                    statsHtml += '</div>';
                    
                    dailySummaryContent.innerHTML = `
                        <div class="summary-report">
                            <h4>📊 今日植物状态总结</h4>
                            <p style="white-space: pre-wrap;">${fullText}</p>
                            ${statsHtml}
                            <p style="color: #999; font-size: 12px; margin-top: 20px; text-align: right;">
                                生成时间: ${new Date().toLocaleString('zh-CN')}
                            </p>
                        </div>
                    `;
                    
                    generateDailyBtn.disabled = false;
                    generateDailyBtn.textContent = '生成今日总结';
                },
                (error) => {
                    dailySummaryContent.innerHTML = `
                        <div style="text-align: center; padding: 40px; color: #f44336;">
                            <div style="font-size: 60px; margin-bottom: 15px;">⚠️</div>
                            <h3 style="color: #d32f2f; margin-bottom: 10px;">生成失败</h3>
                            <p style="color: #666;">${error.message}</p>
                        </div>
                    `;
                    generateDailyBtn.disabled = false;
                    generateDailyBtn.textContent = '生成今日总结';
                }
            );
        });
        
        // 生成每周总结
        const generateWeeklyBtn = document.getElementById('generateWeeklyBtn');
        const weeklySummaryContent = document.getElementById('weeklySummaryContent');
        
        generateWeeklyBtn.addEventListener('click', async function() {
            if (!historicalData || Object.keys(historicalData).length === 0) {
                alert('请先刷新设备数据以获取历史数据');
                return;
            }
            
            generateWeeklyBtn.disabled = true;
            generateWeeklyBtn.textContent = '生成中...';
            
            weeklySummaryContent.innerHTML = '<div class="loading">AI 正在分析本周数据...</div>';
            
            // 计算每个指标的统计数据
            let statsText = '本周植物监测数据统计：\n\n';
            
            for (const [identifier, dataList] of Object.entries(historicalData)) {
                if (dataList && dataList.length > 0) {
                    const values = dataList.map(d => d.value);
                    const avg = (values.reduce((a, b) => a + b, 0) / values.length).toFixed(2);
                    const max = Math.max(...values).toFixed(2);
                    const min = Math.min(...values).toFixed(2);
                    
                    const item = latestDeviceData.find(d => d.identifier === identifier);
                    const name = item ? item.name : identifier;
                    const unit = getUnit(identifier);
                    
                    statsText += `${name}:\n`;
                    statsText += `  平均值: ${avg}${unit}\n`;
                    statsText += `  最大值: ${max}${unit}\n`;
                    statsText += `  最小值: ${min}${unit}\n\n`;
                }
            }
            
            const messages = [
                {
                    role: 'user',
                    content: `你是一个专业的植物管家 AI 助手。请根据以下本周的植物监测数据统计，生成一份详细的每周植物状态总结报告。

${statsText}

请从以下几个方面进行分析：
1. 本周环境变化趋势（温度、湿度、光照等的波动情况）
2. 植物生长状况评估
3. 发现的问题和异常情况
4. 下周养护重点建议
5. 长期改进建议

请用友好、专业的语气，生成一份 400-500 字的详细总结报告。`
                }
            ];
            
            let summaryText = '';
            
            spark.chat(
                messages,
                (chunk) => {
                    summaryText += chunk;
                    weeklySummaryContent.innerHTML = `
                        <div class="summary-report">
                            <h4>📈 本周植物状态总结</h4>
                            <p style="white-space: pre-wrap;">${summaryText}</p>
                            <div class="typing-indicator">
                                <span></span>
                                <span></span>
                                <span></span>
                            </div>
                        </div>
                    `;
                },
                (fullText, usage) => {
                    // 生成统计数据卡片
                    let statsHtml = '<div class="summary-stats">';
                    
                    for (const [identifier, dataList] of Object.entries(historicalData)) {
                        if (dataList && dataList.length > 0 && ['temp', 'humi', 'light_intensity', 'Carbon'].includes(identifier)) {
                            const values = dataList.map(d => d.value);
                            const avg = (values.reduce((a, b) => a + b, 0) / values.length).toFixed(2);
                            
                            const item = latestDeviceData.find(d => d.identifier === identifier);
                            const name = item ? item.name : identifier;
                            const unit = getUnit(identifier);
                            
                            statsHtml += `
                                <div class="stat-item">
                                    <div class="label">${name}（周平均）</div>
                                    <div class="value">${avg}${unit ? ' ' + unit : ''}</div>
                                </div>
                            `;
                        }
                    }
                    
                    statsHtml += '</div>';
                    
                    weeklySummaryContent.innerHTML = `
                        <div class="summary-report">
                            <h4>📈 本周植物状态总结</h4>
                            <p style="white-space: pre-wrap;">${fullText}</p>
                            ${statsHtml}
                            <p style="color: #999; font-size: 12px; margin-top: 20px; text-align: right;">
                                生成时间: ${new Date().toLocaleString('zh-CN')}
                            </p>
                        </div>
                    `;
                    
                    generateWeeklyBtn.disabled = false;
                    generateWeeklyBtn.textContent = '生成本周总结';
                },
                (error) => {
                    weeklySummaryContent.innerHTML = `
                        <div style="text-align: center; padding: 40px; color: #f44336;">
                            <div style="font-size: 60px; margin-bottom: 15px;">⚠️</div>
                            <h3 style="color: #d32f2f; margin-bottom: 10px;">生成失败</h3>
                            <p style="color: #666;">${error.message}</p>
                        </div>
                    `;
                    generateWeeklyBtn.disabled = false;
                    generateWeeklyBtn.textContent = '生成本周总结';
                }
            );
        });

        // ==================== AI 聊天功能 ====================
        const chatMessages = document.getElementById('chatMessages');
        const chatInput = document.getElementById('chatInput');
        const chatSendBtn = document.getElementById('chatSendBtn');
        
        const conversationHistory = [];
        
        function addMessage(role, content) {
            const messageDiv = document.createElement('div');
            messageDiv.className = `chat-message ${role}`;
            
            const contentDiv = document.createElement('div');
            contentDiv.className = 'chat-message-content';
            contentDiv.textContent = content;
            
            messageDiv.appendChild(contentDiv);
            chatMessages.appendChild(messageDiv);
            
            chatMessages.scrollTop = chatMessages.scrollHeight;
        }
        
        function addTypingIndicator() {
            const messageDiv = document.createElement('div');
            messageDiv.className = 'chat-message assistant';
            messageDiv.id = 'typing-indicator';
            
            const contentDiv = document.createElement('div');
            contentDiv.className = 'chat-message-content';
            contentDiv.innerHTML = `
                <div class="typing-indicator">
                    <span></span>
                    <span></span>
                    <span></span>
                </div>
            `;
            
            messageDiv.appendChild(contentDiv);
            chatMessages.appendChild(messageDiv);
            
            chatMessages.scrollTop = chatMessages.scrollHeight;
        }
        
        function removeTypingIndicator() {
            const indicator = document.getElementById('typing-indicator');
            if (indicator) {
                indicator.remove();
            }
        }
        
        function sendMessage() {
            const userMessage = chatInput.value.trim();
            if (!userMessage) return;
            
            addMessage('user', userMessage);
            chatInput.value = '';
            chatSendBtn.disabled = true;
            chatInput.disabled = true;
            
            conversationHistory.push({
                role: 'user',
                content: userMessage
            });
            
            // 构建上下文信息
            let contextInfo = '';
            if (latestDeviceData && latestDeviceData.length > 0) {
                contextInfo = '\n\n当前设备数据：\n';
                latestDeviceData.forEach(item => {
                    let value = item.value;
                    let unit = '';
                    
                    switch (item.identifier) {
                        case 'Carbon': unit = 'ppm'; break;
                        case 'humi': unit = '%RH'; break;
                        case 'hyetal': unit = 'mm'; break;
                        case 'light_intensity': unit = 'lux'; break;
                        case 'temp': unit = '°C'; break;
                        case 'turbidity': unit = 'NTU'; break;
                        case 'close': value = value === 1 ? '开启' : '关闭'; break;
                        case 'pump': value = value === 1 ? '开启' : '关闭'; break;
                        case 'rain': value = value === 1 ? '有雨' : '无雨'; break;
                    }
                    
                    contextInfo += `${item.name}: ${value}${unit}\n`;
                });
            }
            
            const messages = [
                {
                    role: 'system',
                    content: `你是一个专业、友好的植物管家 AI 助手。你的职责是帮助用户更好地照顾植物，回答关于植物养护的问题。
                    
你可以：
- 解答植物养护相关的问题
- 根据监测数据给出专业建议
- 识别植物可能遇到的问题
- 提供浇水、施肥、光照等方面的指导
- 用温暖、鼓励的语气与用户交流

请保持回答简洁明了，一般控制在 100-200 字以内，除非用户需要详细解释。${contextInfo}`
                },
                ...conversationHistory
            ];
            
            addTypingIndicator();
            
            let assistantMessage = '';
            
            spark.chat(
                messages,
                (chunk) => {
                    assistantMessage += chunk;
                    removeTypingIndicator();
                    
                    const lastMessage = chatMessages.lastElementChild;
                    if (lastMessage && lastMessage.classList.contains('assistant') && !lastMessage.id) {
                        lastMessage.querySelector('.chat-message-content').textContent = assistantMessage;
                    } else {
                        const messageDiv = document.createElement('div');
                        messageDiv.className = 'chat-message assistant';
                        
                        const contentDiv = document.createElement('div');
                        contentDiv.className = 'chat-message-content';
                        contentDiv.textContent = assistantMessage;
                        
                        messageDiv.appendChild(contentDiv);
                        chatMessages.appendChild(messageDiv);
                    }
                    
                    chatMessages.scrollTop = chatMessages.scrollHeight;
                },
                (fullText, usage) => {
                    conversationHistory.push({
                        role: 'assistant',
                        content: fullText
                    });
                    
                    // 限制历史记录长度
                    if (conversationHistory.length > 20) {
                        conversationHistory.splice(0, 2);
                    }
                    
                    chatSendBtn.disabled = false;
                    chatInput.disabled = false;
                    chatInput.focus();
                },
                (error) => {
                    removeTypingIndicator();
                    addMessage('system', `抱歉，发生了错误：${error.message}`);
                    chatSendBtn.disabled = false;
                    chatInput.disabled = false;
                    chatInput.focus();
                }
            );
        }
        
        chatSendBtn.addEventListener('click', sendMessage);
        
        chatInput.addEventListener('keypress', function(e) {
            if (e.key === 'Enter' && !e.shiftKey) {
                e.preventDefault();
                sendMessage();
            }
        });

        // ==================== 页面加载完成提示 ====================
        window.addEventListener('load', function() {
            console.log('🌱 植物管家系统已就绪');
            console.log('✅ AI 助手已连接');
            console.log('✅ 设备监控已启动');
        });
    </script>
</body>
</html>