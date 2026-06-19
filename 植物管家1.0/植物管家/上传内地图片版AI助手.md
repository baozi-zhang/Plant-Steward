<!DOCTYPE html>
<html lang="zh-CN">
	<head>
		<meta charset="UTF-8">
		<meta name="viewport" content="width=device-width, initial-scale=1.0">
		<script src="https://cdn.jsdelivr.net/npm/html2canvas@1.4.1/dist/html2canvas.min.js"></script>
		<title>植物管家系统 - Plant Guardian System</title>
		<style>
			* {
				margin: 0;
				padding: 0;
				box-sizing: border-box;
			}

			body {
				font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
				background: linear-gradient(135deg, #e8f5e9 0%, #c8e6c9 100%);
				min-height: 100vh;
			}

			/* 侧边栏样式 */
			.sidebar {
				position: fixed;
				left: 0;
				top: 0;
				width: 250px;
				height: 100vh;
				background: linear-gradient(180deg, #2e7d32 0%, #1b5e20 100%);
				color: white;
				padding: 30px 0;
				box-shadow: 4px 0 20px rgba(0, 0, 0, 0.1);
				z-index: 1000;
			}

			.sidebar-logo {
				text-align: center;
				padding: 0 20px 30px;
				border-bottom: 2px solid rgba(255, 255, 255, 0.2);
				margin-bottom: 30px;
				font-size: 24px;
				font-weight: bold;
				letter-spacing: 1px;
			}

			.subtitle {
				font-size: 12px;
				color: #c8e6c9;
				margin-top: 8px;
				font-weight: normal;
				letter-spacing: 0.5px;
			}

			/* 图片预览容器动画 */
			#monitorImagePreview {
				animation: slideDown 0.3s ease-out;
			}

			@keyframes slideDown {
				from {
					opacity: 0;
					transform: translateY(-10px);
				}

				to {
					opacity: 1;
					transform: translateY(0);
				}
			}

			/* 上传按钮悬停效果 */
			.chat-input-container button[title="上传图片"]:hover {
				transform: scale(1.05);
				box-shadow: 0 4px 12px rgba(129, 199, 132, 0.6);
			}

			/* 删除按钮悬停效果 */
			#monitorImagePreview button:hover {
				background: #d32f2f;
				transform: scale(1.1);
			}

			/* 确保输入框不会被挤压 */
			.chat-input-container input[type="text"] {
				min-width: 150px;
			}

			.sidebar-menu {
				list-style: none;
			}

			.sidebar-menu li {
				margin: 5px 0;
			}

			.sidebar-menu a {
				display: flex;
				align-items: center;
				padding: 15px 25px;
				color: white;
				text-decoration: none;
				transition: all 0.3s;
				border-left: 4px solid transparent;
			}

			.sidebar-menu a:hover {
				background: rgba(255, 255, 255, 0.1);
				border-left-color: #81c784;
				padding-left: 30px;
			}

			.sidebar-menu a.active {
				background: rgba(255, 255, 255, 0.15);
				border-left-color: #c8e6c9;
				font-weight: 600;
			}

			.sidebar-menu .icon {
				margin-right: 12px;
				font-size: 20px;
			}

			/* 主内容区域 */
			.main-content {
				margin-left: 250px;
				padding: 30px;
				min-height: 100vh;
				width: calc(100% - 250px);
			}

			/* 欢迎栏 */
			.welcome-bar {
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 25px 30px;
				border-radius: 15px;
				margin-bottom: 30px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				display: flex;
				justify-content: space-between;
				align-items: center;
				border: 2px solid #c8e6c9;
			}

			.welcome-text h2 {
				color: #2e7d32;
				margin-bottom: 8px;
				font-size: 28px;
			}

			.welcome-text p {
				color: #66bb6a;
				font-size: 15px;
			}

			.time-widget {
				display: flex;
				align-items: center;
				gap: 15px;
				background: linear-gradient(135deg, #e3f2fd, #bbdefb);
				padding: 15px 25px;
				border-radius: 12px;
				border: 2px solid #42a5f5;
				box-shadow: 0 4px 15px rgba(66, 165, 245, 0.2);
			}

			.time-widget .icon {
				font-size: 40px;
			}

			.time-info .current-time {
				font-size: 24px;
				font-weight: bold;
				color: #1565c0;
				font-family: 'Courier New', monospace;
			}

			.time-info .current-date {
				font-size: 13px;
				color: #1976d2;
				margin-top: 4px;
			}

			/* 内容区域 */
			.content-section {
				display: none;
				animation: fadeIn 0.5s ease-in;
			}

			.content-section.active {
				display: block;
			}

			@keyframes fadeIn {
				from {
					opacity: 0;
					transform: translateY(20px);
				}

				to {
					opacity: 1;
					transform: translateY(0);
				}
			}

			.section-title {
				color: #2e7d32;
				font-size: 32px;
				margin-bottom: 25px;
				padding-bottom: 15px;
				border-bottom: 3px solid #c8e6c9;
				display: flex;
				align-items: center;
				gap: 12px;
			}

			/* 状态检测区域 */
			.status-detection {
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 30px;
				border-radius: 15px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				border: 2px solid #c8e6c9;
			}

			.status-detection h3 {
				color: #2e7d32;
				margin-bottom: 10px;
				font-size: 22px;
			}

			.status-detection p {
				color: #66bb6a;
				margin-bottom: 25px;
				font-size: 15px;
			}

			/* 数据卡片网格 */
			.data-grid {
				display: grid;
				grid-template-columns: repeat(auto-fill, minmax(200px, 1fr));
				gap: 20px;
				margin-top: 20px;
			}

			.data-card {
				background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
				padding: 25px;
				border-radius: 15px;
				text-align: center;
				transition: all 0.3s;
				border: 2px solid #a5d6a7;
				cursor: pointer;
			}

			.data-card:hover {
				transform: translateY(-5px);
				box-shadow: 0 8px 25px rgba(102, 187, 106, 0.3);
				border-color: #66bb6a;
			}

			.data-card .icon {
				font-size: 48px;
				margin-bottom: 15px;
				display: block;
			}

			.data-card .label {
				color: #2e7d32;
				font-size: 14px;
				margin-bottom: 10px;
				font-weight: 600;
			}

			.data-card .value {
				color: #1b5e20;
				font-size: 28px;
				font-weight: bold;
			}

			/* 阈值提示 */
			.threshold-info {
				margin-top: 10px;
				padding: 8px 12px;
				border-radius: 8px;
				font-size: 12px;
				background: #fff3e0;
				color: #e65100;
				border: 1px solid #ffb74d;
			}

			.threshold-normal {
				background: #e8f5e9;
				color: #2e7d32;
				border-color: #81c784;
			}

			/* 数据卡片与图表组合 */
			.data-with-chart {
				display: flex;
				gap: 20px;
				margin-bottom: 20px;
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 20px;
				border-radius: 15px;
				border: 2px solid #c8e6c9;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
			}

			.data-card-wrapper {
				flex: 0 0 220px;
			}

			.chart-container {
				flex: 1;
				min-width: 0;
			}

			.chart-header {
				display: flex;
				justify-content: space-between;
				align-items: center;
				margin-bottom: 15px;
				padding-bottom: 10px;
				border-bottom: 2px solid #c8e6c9;
			}

			.chart-title {
				color: #2e7d32;
				font-weight: 600;
				font-size: 16px;
			}

			.chart-controls {
				display: flex;
				gap: 10px;
				align-items: center;
			}

			.time-range {
				color: #66bb6a;
				font-size: 14px;
				font-weight: 600;
			}

			.chart-btn {
				padding: 6px 12px;
				background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
				border: 2px solid #a5d6a7;
				border-radius: 8px;
				cursor: pointer;
				font-size: 12px;
				font-weight: 600;
				color: #2e7d32;
				transition: all 0.3s;
			}

			.chart-btn:hover {
				background: linear-gradient(135deg, #c8e6c9, #a5d6a7);
				border-color: #66bb6a;
				transform: translateY(-2px);
			}

			.chart-canvas {
				height: 250px;
				position: relative;
			}

			/* 监控界面样式 */
			.monitor-container {
				display: flex;
				gap: 25px;
			}

			.monitor-main {
				flex: 1;
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 25px;
				border-radius: 15px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				border: 2px solid #c8e6c9;
			}

			.monitor-input {
				display: flex;
				gap: 15px;
				margin-bottom: 20px;
			}

			.monitor-input input {
				flex: 1;
				padding: 12px 18px;
				border: 2px solid #c8e6c9;
				border-radius: 10px;
				font-size: 15px;
				transition: all 0.3s;
			}

			.monitor-input input:focus {
				outline: none;
				border-color: #66bb6a;
				box-shadow: 0 0 15px rgba(102, 187, 106, 0.3);
			}

			.monitor-input button {
				padding: 12px 30px;
				background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
				color: white;
				border: none;
				border-radius: 10px;
				cursor: pointer;
				font-weight: bold;
				font-size: 15px;
				transition: all 0.3s;
				box-shadow: 0 4px 15px rgba(102, 187, 106, 0.4);
			}

			.monitor-input button:hover {
				background: linear-gradient(135deg, #43a047 0%, #2e7d32 100%);
				transform: translateY(-2px);
				box-shadow: 0 6px 20px rgba(102, 187, 106, 0.6);
			}

			.monitor-frame {
				width: 600px;
				/* 从 650px 改为 600px，给AI助手腾出空间 */
				height: 500px;
				background: linear-gradient(135deg, #f5f5f5, #e0e0e0);
				border-radius: 12px;
				overflow: hidden;
				border: 3px solid #c8e6c9;
			}

			.monitor-sidebar {
				width: 450px;
				/* 从 350px 改为 450px */
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 25px;
				border-radius: 15px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				border: 2px solid #c8e6c9;
			}

			.monitor-sidebar h3 {
				color: #2e7d32;
				margin-bottom: 20px;
				font-size: 20px;
				padding-bottom: 12px;
				border-bottom: 2px solid #c8e6c9;
			}

			/* 总结标签 */
			.summary-tabs {
				display: flex;
				gap: 15px;
				margin-bottom: 25px;
			}

			.summary-tab {
				flex: 1;
				padding: 15px 20px;
				background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
				border: 2px solid #a5d6a7;
				border-radius: 12px;
				text-align: center;
				cursor: pointer;
				transition: all 0.3s;
				font-weight: 600;
				color: #2e7d32;
			}

			.summary-tab:hover {
				background: linear-gradient(135deg, #c8e6c9, #a5d6a7);
				transform: translateY(-3px);
				box-shadow: 0 5px 20px rgba(102, 187, 106, 0.3);
			}

			.summary-tab.active {
				background: linear-gradient(135deg, #66bb6a, #43a047);
				color: white;
				border-color: #2e7d32;
				box-shadow: 0 5px 20px rgba(102, 187, 106, 0.4);
			}

			.summary-content {
				display: none;
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 30px;
				border-radius: 15px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				border: 2px solid #c8e6c9;
			}

			.summary-content.active {
				display: block;
				animation: fadeIn 0.5s ease-in;
			}

			.summary-content h3 {
				color: #2e7d32;
				margin-bottom: 20px;
				font-size: 24px;
			}

			/* 生成按钮 */
			.generate-btn {
				width: 100%;
				padding: 15px;
				background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
				color: white;
				border: none;
				border-radius: 12px;
				cursor: pointer;
				font-weight: bold;
				font-size: 16px;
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

			/* 导出按钮 */
			.export-btn {
				width: 100%;
				padding: 12px;
				background: linear-gradient(135deg, #42a5f5 0%, #1e88e5 100%);
				color: white;
				border: none;
				border-radius: 10px;
				cursor: pointer;
				font-weight: bold;
				font-size: 14px;
				transition: all 0.3s;
				box-shadow: 0 4px 15px rgba(66, 165, 245, 0.4);
				margin-bottom: 20px;
			}

			.export-btn:hover {
				background: linear-gradient(135deg, #1e88e5 0%, #1565c0 100%);
				transform: translateY(-2px);
				box-shadow: 0 6px 20px rgba(66, 165, 245, 0.6);
			}

			/* 总结报告样式 */
			.summary-report {
				background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
				padding: 25px;
				border-radius: 12px;
				border: 2px solid #a5d6a7;
				margin-bottom: 20px;
			}

			.summary-report h4 {
				color: #2e7d32;
				margin-bottom: 15px;
				font-size: 20px;
			}

			.summary-report p {
				color: #1b5e20;
				line-height: 1.8;
				font-size: 15px;
			}

			/* 统计数据样式 */
			.summary-stats {
				display: grid;
				grid-template-columns: repeat(auto-fill, minmax(150px, 1fr));
				gap: 15px;
				margin-top: 20px;
			}

			.stat-item {
				background: linear-gradient(135deg, #ffffff, #f1f8e9);
				padding: 15px;
				border-radius: 10px;
				text-align: center;
				border: 2px solid #c8e6c9;
			}

			.stat-item .label {
				color: #66bb6a;
				font-size: 13px;
				margin-bottom: 8px;
			}

			.stat-item .value {
				color: #2e7d32;
				font-size: 20px;
				font-weight: bold;
			}

			.chat-container {
				display: flex;
				flex-direction: column;
				height: 650px;
				/* 从 600px 改为 650px */
			}

			.chat-messages {
				flex: 1;
				overflow-y: auto;
				padding: 20px;
				background: linear-gradient(135deg, #f5f5f5, #e8f5e9);
				border-radius: 12px;
				margin-bottom: 15px;
				border: 2px solid #c8e6c9;
			}

			.chat-message {
				margin-bottom: 15px;
				display: flex;
				animation: slideIn 0.3s ease-out;
			}

			@keyframes slideIn {
				from {
					opacity: 0;
					transform: translateX(-20px);
				}

				to {
					opacity: 1;
					transform: translateX(0);
				}
			}

			.chat-message.user {
				justify-content: flex-end;
			}

			.chat-message-content {
				max-width: 75%;
				padding: 12px 18px;
				border-radius: 12px;
				line-height: 1.6;
				font-size: 14px;
			}

			.chat-message.user .chat-message-content {
				background: linear-gradient(135deg, #66bb6a, #43a047);
				color: white;
				border-bottom-right-radius: 4px;
			}

			.chat-message.assistant .chat-message-content {
				background: linear-gradient(135deg, #ffffff, #f1f8e9);
				color: #1b5e20;
				border: 2px solid #c8e6c9;
				border-bottom-left-radius: 4px;
			}

			.chat-message.system .chat-message-content {
				background: linear-gradient(135deg, #e3f2fd, #bbdefb);
				color: #1565c0;
				border: 2px solid #90caf9;
				max-width: 100%;
				text-align: center;
			}

			.chat-input-container {
				display: flex;
				flex-direction: column;
				/* 改为垂直布局 */
				gap: 10px;
			}

			.chat-input-container input {
				flex: 1;
				padding: 14px 20px;
				/* 从 12px 18px 改为 14px 20px */
				border: 2px solid #c8e6c9;
				border-radius: 10px;
				font-size: 15px;
				/* 从 14px 改为 15px */
				transition: all 0.3s;
			}

			.chat-input-container input:focus {
				outline: none;
				border-color: #66bb6a;
				box-shadow: 0 0 15px rgba(102, 187, 106, 0.3);
			}

			.chat-input-container button {
				padding: 14px 30px;
				/* 从 12px 25px 改为 14px 30px */
				background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
				color: white;
				border: none;
				border-radius: 10px;
				cursor: pointer;
				font-weight: bold;
				font-size: 15px;
				/* 从 14px 改为 15px */
				transition: all 0.3s;
				box-shadow: 0 4px 15px rgba(102, 187, 106, 0.4);
			}

			.chat-input-container button:hover {
				background: linear-gradient(135deg, #43a047 0%, #2e7d32 100%);
				transform: translateY(-2px);
				box-shadow: 0 6px 20px rgba(102, 187, 106, 0.6);
			}

			.chat-input-container button:disabled {
				opacity: 0.6;
				cursor: not-allowed;
			}

			/* 个人中心样式 */
			.profile-info {
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 30px;
				border-radius: 15px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				border: 2px solid #c8e6c9;
				margin-bottom: 25px;
				display: flex;
				align-items: center;
				gap: 25px;
			}

			.profile-avatar {
				width: 100px;
				height: 100px;
				border-radius: 50%;
				background: linear-gradient(135deg, #66bb6a, #43a047);
				display: flex;
				align-items: center;
				justify-content: center;
				font-size: 40px;
				color: white;
				font-weight: bold;
				cursor: pointer;
				transition: all 0.3s;
				border: 4px solid #c8e6c9;
				position: relative;
				overflow: hidden;
			}

			.profile-avatar:hover {
				transform: scale(1.05);
				box-shadow: 0 8px 25px rgba(102, 187, 106, 0.4);
			}

			.profile-avatar input[type="file"] {
				display: none;
			}

			.profile-details h3 {
				color: #2e7d32;
				font-size: 28px;
				margin-bottom: 8px;
			}

			.profile-details p {
				color: #66bb6a;
				font-size: 15px;
			}

			.profile-settings {
				display: grid;
				grid-template-columns: repeat(auto-fill, minmax(300px, 1fr));
				gap: 20px;
			}

			.setting-item {
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 25px;
				border-radius: 15px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				border: 2px solid #c8e6c9;
				cursor: pointer;
				transition: all 0.3s;
			}

			.setting-item:hover {
				transform: translateY(-5px);
				box-shadow: 0 8px 25px rgba(102, 187, 106, 0.3);
				border-color: #66bb6a;
			}

			.setting-item h4 {
				color: #2e7d32;
				margin-bottom: 10px;
				font-size: 20px;
			}

			.setting-item p {
				color: #66bb6a;
				font-size: 14px;
				line-height: 1.6;
			}

			/* 刷新按钮 */
			.refresh-btn {
				width: 100%;
				padding: 15px;
				background: linear-gradient(135deg, #81c784 0%, #66bb6a 100%);
				color: white;
				border: none;
				border-radius: 12px;
				cursor: pointer;
				font-weight: bold;
				font-size: 15px;
				transition: all 0.3s;
				box-shadow: 0 4px 15px rgba(129, 199, 132, 0.4);
				margin-bottom: 20px;
			}

			.refresh-btn:hover {
				background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
				transform: translateY(-2px);
				box-shadow: 0 6px 20px rgba(129, 199, 132, 0.6);
			}

			.refresh-btn:disabled {
				opacity: 0.6;
				cursor: not-allowed;
			}

			/* 状态指示器 */
			.status-on {
				border-color: #66bb6a !important;
				background: linear-gradient(135deg, #c8e6c9, #a5d6a7) !important;
			}

			.status-off {
				border-color: #bdbdbd !important;
				background: linear-gradient(135deg, #f5f5f5, #e0e0e0) !important;
			}

			.status-rain {
				border-color: #42a5f5 !important;
				background: linear-gradient(135deg, #e3f2fd, #bbdefb) !important;
			}

			.status-clear {
				border-color: #ffb74d !important;
				background: linear-gradient(135deg, #fff3e0, #ffe0b2) !important;
			}

			/* 加载动画 */
			.loading {
				text-align: center;
				padding: 50px;
				color: #66bb6a;
				font-size: 18px;
			}

			.loading::after {
				content: '...';
				animation: dots 1.5s steps(4, end) infinite;
			}

			@keyframes dots {

				0%,
				20% {
					content: '.';
				}

				40% {
					content: '..';
				}

				60%,
				100% {
					content: '...';
				}
			}

			/* 打字指示器 */
			.typing-indicator {
				display: inline-flex;
				gap: 5px;
				padding: 10px;
			}

			.typing-indicator span {
				width: 8px;
				height: 8px;
				background: #66bb6a;
				border-radius: 50%;
				animation: typing 1.4s infinite;
			}

			.typing-indicator span:nth-child(2) {
				animation-delay: 0.2s;
			}

			.typing-indicator span:nth-child(3) {
				animation-delay: 0.4s;
			}

			@keyframes typing {

				0%,
				60%,
				100% {
					transform: translateY(0);
				}

				30% {
					transform: translateY(-10px);
				}
			}

			/* 弹窗样式 */
			.modal {
				display: none;
				position: fixed;
				z-index: 1000;
				left: 0;
				top: 0;
				width: 100%;
				height: 100%;
				background: rgba(0, 0, 0, 0.6);
				backdrop-filter: blur(5px);
				animation: fadeIn 0.3s ease-out;
			}

			.modal.active {
				display: flex;
				justify-content: center;
				align-items: center;
			}

			.modal-content {
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 35px;
				border-radius: 20px;
				max-width: 500px;
				width: 90%;
				box-shadow: 0 15px 50px rgba(0, 0, 0, 0.3);
				border: 3px solid #c8e6c9;
				animation: slideUp 0.4s ease-out;
				position: relative;
			}

			@keyframes slideUp {
				from {
					opacity: 0;
					transform: translateY(50px);
				}

				to {
					opacity: 1;
					transform: translateY(0);
				}
			}

			.modal-header {
				display: flex;
				justify-content: space-between;
				align-items: center;
				margin-bottom: 25px;
				padding-bottom: 15px;
				border-bottom: 3px solid #c8e6c9;
			}

			.modal-header h3 {
				color: #2e7d32;
				font-size: 24px;
				display: flex;
				align-items: center;
				gap: 10px;
			}

			.modal-close {
				background: none;
				border: none;
				font-size: 28px;
				cursor: pointer;
				color: #999;
				transition: all 0.3s;
				width: 35px;
				height: 35px;
				display: flex;
				align-items: center;
				justify-content: center;
				border-radius: 50%;
			}

			.modal-close:hover {
				background: #ffebee;
				color: #f44336;
				transform: rotate(90deg);
			}

			.modal-body {
				margin-bottom: 25px;
			}

			.form-group {
				margin-bottom: 20px;
			}

			.form-group label {
				display: block;
				color: #2e7d32;
				font-weight: 600;
				margin-bottom: 8px;
				font-size: 14px;
			}

			.form-group input,
			.form-group textarea,
			.form-group select {
				width: 100%;
				padding: 12px 15px;
				border: 2px solid #c8e6c9;
				border-radius: 10px;
				font-size: 14px;
				transition: all 0.3s;
				font-family: inherit;
			}

			.form-group input:focus,
			.form-group textarea:focus,
			.form-group select:focus {
				outline: none;
				border-color: #66bb6a;
				box-shadow: 0 0 15px rgba(102, 187, 106, 0.3);
			}

			.form-group textarea {
				resize: vertical;
				min-height: 100px;
			}

			.modal-footer {
				display: flex;
				gap: 12px;
				justify-content: flex-end;
			}

			.modal-footer button {
				padding: 12px 25px;
				border: none;
				border-radius: 10px;
				cursor: pointer;
				font-weight: bold;
				font-size: 14px;
				transition: all 0.3s;
			}

			.btn-primary {
				background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
				color: white;
				box-shadow: 0 4px 15px rgba(102, 187, 106, 0.4);
			}

			.btn-primary:hover {
				background: linear-gradient(135deg, #43a047 0%, #2e7d32 100%);
				transform: translateY(-2px);
				box-shadow: 0 6px 20px rgba(102, 187, 106, 0.6);
			}

			.btn-secondary {
				background: linear-gradient(135deg, #e0e0e0 0%, #bdbdbd 100%);
				color: #424242;
			}

			.btn-secondary:hover {
				background: linear-gradient(135deg, #bdbdbd 0%, #9e9e9e 100%);
				transform: translateY(-2px);
			}

			/* 生长记录样式 */
			.growth-records {
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 30px;
				border-radius: 15px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				border: 2px solid #c8e6c9;
			}

			.growth-records-header {
				display: flex;
				justify-content: space-between;
				align-items: center;
				margin-bottom: 25px;
				padding-bottom: 15px;
				border-bottom: 3px solid #c8e6c9;
			}

			.growth-records-header h3 {
				color: #2e7d32;
				font-size: 24px;
			}

			.add-record-btn {
				padding: 12px 25px;
				background: linear-gradient(135deg, #66bb6a 0%, #43a047 100%);
				color: white;
				border: none;
				border-radius: 10px;
				cursor: pointer;
				font-weight: bold;
				font-size: 14px;
				transition: all 0.3s;
				box-shadow: 0 4px 15px rgba(102, 187, 106, 0.4);
			}

			.add-record-btn:hover {
				background: linear-gradient(135deg, #43a047 0%, #2e7d32 100%);
				transform: translateY(-2px);
				box-shadow: 0 6px 20px rgba(102, 187, 106, 0.6);
			}

			.growth-record-item {
				background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
				padding: 20px;
				border-radius: 12px;
				margin-bottom: 15px;
				border: 2px solid #a5d6a7;
				transition: all 0.3s;
			}

			.growth-record-item:hover {
				transform: translateX(5px);
				box-shadow: 0 5px 20px rgba(102, 187, 106, 0.3);
			}

			.record-header {
				display: flex;
				justify-content: space-between;
				align-items: center;
				margin-bottom: 12px;
			}

			.record-date {
				color: #2e7d32;
				font-weight: 600;
				font-size: 15px;
			}

			.record-actions button {
				background: none;
				border: none;
				cursor: pointer;
				font-size: 20px;
				padding: 5px 10px;
				border-radius: 8px;
				transition: all 0.3s;
			}

			.record-actions button:hover {
				background: rgba(244, 67, 54, 0.1);
				transform: scale(1.1);
			}

			.record-content {
				color: #1b5e20;
				line-height: 1.6;
				font-size: 14px;
			}

			/* 响应式设计 */
			@media (max-width: 768px) {
				.sidebar {
					width: 200px;
				}

				.main-content {
					margin-left: 200px;
					width: calc(100% - 200px);
				}

				.data-grid {
					grid-template-columns: repeat(auto-fill, minmax(150px, 1fr));
				}

				.monitor-container {
					flex-direction: column;
				}

				.monitor-sidebar {
					width: 100%;
				}

				.data-with-chart {
					flex-direction: column;
				}

				.data-card-wrapper {
					flex: 1;
				}
			}

			@media (max-width: 480px) {
				.sidebar {
					width: 60px;
				}

				.sidebar-logo,
				.sidebar-menu span {
					display: none;
				}

				.sidebar-menu a {
					justify-content: center;
					padding: 15px;
				}

				.main-content {
					margin-left: 60px;
					width: calc(100% - 60px);
					padding: 15px;
				}

				.welcome-bar {
					flex-direction: column;
					text-align: center;
				}

				.data-grid {
					grid-template-columns: 1fr;
				}
			}

			/* 滚动条样式 */
			::-webkit-scrollbar {
				width: 10px;
				height: 10px;
			}

			::-webkit-scrollbar-track {
				background: #f1f8e9;
				border-radius: 5px;
			}

			::-webkit-scrollbar-thumb {
				background: linear-gradient(135deg, #66bb6a, #43a047);
				border-radius: 5px;
			}

			::-webkit-scrollbar-thumb:hover {
				background: linear-gradient(135deg, #43a047, #2e7d32);
			}

			/* 👇👇👇 添加植物管理样式 */

			/* 我的植物区域 */
			.my-plants-section {
				margin-top: 40px;
				background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%);
				padding: 30px;
				border-radius: 15px;
				box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
				border: 2px solid #c8e6c9;
			}

			.my-plants-section .section-header {
				display: flex;
				justify-content: space-between;
				align-items: center;
				margin-bottom: 25px;
				padding-bottom: 15px;
				border-bottom: 2px solid #e0e0e0;
			}

			.my-plants-section .section-header h3 {
				color: #2e7d32;
				font-size: 24px;
				margin: 0;
			}

			.plant-count {
				background: linear-gradient(135deg, #66bb6a, #43a047);
				color: white;
				padding: 6px 16px;
				border-radius: 20px;
				font-size: 14px;
				font-weight: bold;
			}

			/* 植物网格布局 */
			.plants-grid {
				display: grid;
				grid-template-columns: repeat(auto-fill, minmax(220px, 1fr));
				gap: 20px;
				margin-top: 20px;
			}

			/* 植物卡片 */
			.plant-card {
				background: linear-gradient(135deg, #ffffff, #e8f5e9);
				border: 2px solid #81c784;
				border-radius: 12px;
				padding: 20px;
				cursor: pointer;
				transition: all 0.3s;
				position: relative;
			}

			.plant-card:hover {
				transform: translateY(-5px);
				box-shadow: 0 8px 20px rgba(129, 199, 132, 0.3);
				border-color: #66bb6a;
			}

			.plant-card-icon {
				font-size: 48px;
				text-align: center;
				margin-bottom: 15px;
			}

			.plant-card-name {
				font-size: 18px;
				font-weight: bold;
				color: #2e7d32;
				text-align: center;
				margin-bottom: 8px;
			}

			.plant-card-type {
				font-size: 13px;
				color: #66bb6a;
				text-align: center;
				margin-bottom: 8px;
			}

			.plant-card-time {
				font-size: 11px;
				color: #9e9e9e;
				text-align: center;
			}

			.plant-card-badge {
				position: absolute;
				top: 10px;
				right: 10px;
				background: #4caf50;
				color: white;
				padding: 4px 10px;
				border-radius: 12px;
				font-size: 10px;
				font-weight: bold;
			}

			/* 空状态 */
			.empty-plants {
				text-align: center;
				padding: 60px 20px;
				color: #81c784;
			}

			.empty-plants-icon {
				font-size: 80px;
				margin-bottom: 20px;
			}

			.empty-plants p {
				font-size: 16px;
				color: #66bb6a;
			}

			/* 植物详情 */
			.plant-detail-info {
				display: flex;
				flex-direction: column;
				gap: 15px;
			}

			.detail-item {
				padding: 12px 0;
				border-bottom: 1px solid #e0e0e0;
			}

			.detail-item:last-child {
				border-bottom: none;
			}

			.detail-item strong {
				color: #2e7d32;
				display: block;
				margin-bottom: 8px;
				font-size: 15px;
			}

			.detail-item span {
				color: #555;
				font-size: 14px;
			}

			#encyclopediaContent {
				margin-top: 10px;
				padding: 15px;
				background: linear-gradient(135deg, #f5f5f5, #e8f5e9);
				border-radius: 8px;
				line-height: 1.8;
				color: #333;
				border-left: 4px solid #66bb6a;
			}

			.btn-danger {
				background: linear-gradient(135deg, #ef5350, #e53935);
				color: white;
				border: none;
				padding: 12px 24px;
				border-radius: 10px;
				cursor: pointer;
				font-size: 16px;
				font-weight: bold;
				transition: all 0.3s;
			}

			.btn-danger:hover {
				transform: translateY(-2px);
				box-shadow: 0 6px 15px rgba(229, 57, 53, 0.4);
			}

			/* 👇👇👇 添加照片上传样式 */

			/* 照片上传区域 */
			.photo-upload-area {
				border: 2px dashed #81c784;
				border-radius: 12px;
				padding: 20px;
				text-align: center;
				cursor: pointer;
				transition: all 0.3s;
				background: linear-gradient(135deg, #f5f5f5, #e8f5e9);
			}

			.photo-upload-area:hover {
				border-color: #66bb6a;
				background: linear-gradient(135deg, #e8f5e9, #c8e6c9);
				transform: scale(1.02);
			}

			.photo-preview {
				min-height: 150px;
				display: flex;
				align-items: center;
				justify-content: center;
			}

			.upload-placeholder {
				color: #81c784;
			}

			.upload-placeholder p {
				margin: 10px 0 5px 0;
				font-size: 14px;
				color: #66bb6a;
			}

			.photo-preview img {
				max-width: 100%;
				max-height: 300px;
				border-radius: 8px;
				box-shadow: 0 4px 10px rgba(0, 0, 0, 0.1);
			}

			.btn-remove-photo {
				margin-top: 10px;
				background: linear-gradient(135deg, #ef5350, #e53935);
				color: white;
				border: none;
				padding: 8px 16px;
				border-radius: 8px;
				cursor: pointer;
				font-size: 14px;
				transition: all 0.3s;
			}

			.btn-remove-photo:hover {
				transform: translateY(-2px);
				box-shadow: 0 4px 10px rgba(229, 57, 53, 0.3);
			}

			/* 记录卡片中的照片显示 */
			.record-photo {
				margin-top: 15px;
				text-align: center;
			}

			.record-photo img {
				max-width: 100%;
				max-height: 200px;
				border-radius: 8px;
				box-shadow: 0 4px 10px rgba(0, 0, 0, 0.1);
				cursor: pointer;
				transition: transform 0.3s;
			}

			.record-photo img:hover {
				transform: scale(1.05);
			}

			/* 照片查看弹窗 */
			.photo-viewer-modal {
				position: fixed;
				top: 0;
				left: 0;
				width: 100%;
				height: 100%;
				background: rgba(0, 0, 0, 0.9);
				display: none;
				align-items: center;
				justify-content: center;
				z-index: 10000;
			}

			.photo-viewer-modal.active {
				display: flex;
			}

			.photo-viewer-content {
				max-width: 90%;
				max-height: 90%;
				position: relative;
			}

			.photo-viewer-content img {
				max-width: 100%;
				max-height: 90vh;
				border-radius: 8px;
			}

			.photo-viewer-close {
				position: absolute;
				top: -40px;
				right: 0;
				background: white;
				border: none;
				width: 40px;
				height: 40px;
				border-radius: 50%;
				font-size: 24px;
				cursor: pointer;
				color: #333;
			}
		</style>
	</head>
	<body>
		<!-- 侧边栏 -->
		<div class="sidebar">
			<div class="sidebar-logo">
				🌱 植物管家
				<div class="subtitle">Plant Guardian</div>
			</div>
			<ul class="sidebar-menu">
				<li>
					<a href="#" class="active" data-section="status">
						<span class="icon">📊</span>
						<span>状态检测</span>
					</a>
				</li>
				<li>
					<a href="#" data-section="monitor">
						<span class="icon">📹</span>
						<span>监控界面</span>
					</a>
				</li>
				<li>
					<a href="#" data-section="summary">
						<span class="icon">📝</span>
						<span>植物状态总结</span>
					</a>
				</li>
				<li>
					<a href="#" data-section="records">
						<span class="icon">📖</span>
						<span>生长记录</span>
					</a>
				</li>
				<li>
					<a href="#" data-section="chat">
						<span class="icon">💬</span>
						<span>AI 助手</span>
					</a>
				</li>
				<li>
					<a href="#" data-section="profile">
						<span class="icon">👤</span>
						<span>个人中心</span>
					</a>
				</li>
			</ul>
		</div>


		<div class="main-content">
			<div class="welcome-bar">
				<div class="welcome-text">
					<h2>欢迎回来，zjr！</h2>
					<p>今天是个适合照顾植物的好日子 🌿</p>
				</div>
				<div class="time-widget"> <!-- 这里改了吗？ -->
					<span class="icon">🕐</span>
					<div class="time-info"> <!-- 这里改了吗？ -->
						<div class="current-time" id="currentTime">--:--:--</div>
						<div class="current-date" id="currentDate">----年--月--日</div>
					</div>
				</div>
			</div>
			<!-- 状态检测 -->
			<div id="status" class="content-section active">
				<h2 class="section-title">
					<span>📊</span>
					状态检测
				</h2>
				<div class="status-detection">
					<h3>实时设备数据</h3>
					<p>查看植物生长环境的实时监测数据</p>
					<button id="refreshDataBtn" class="refresh-btn">刷新设备数据</button>
					<div id="deviceDataGrid"></div>
				</div>
			</div>

			<!-- 监控界面 -->
			<div id="monitor" class="content-section">
				<h2 class="section-title">
					<span>📹</span>
					监控界面
				</h2>
				<div class="monitor-container">
					<div class="monitor-main">
						<div class="monitor-input">
							<input type="text" id="monitorUrl" placeholder="http://118.178.168.141:2288/stream"
								value="http://118.178.168.141:2288/stream">
							<button id="loadMonitorBtn">加载监控</button>
						</div>
						<div class="monitor-frame" id="monitorFrame">
							<div
								style="display: flex; align-items: center; justify-content: center; height: 100%; color: #66bb6a; font-size: 18px;">
								<div style="text-align: center;">
									<div style="font-size: 80px; margin-bottom: 20px;">📹</div>
									<p>请输入监控网址并点击"加载监控"</p>
								</div>
							</div>
						</div>
					</div>
					<div class="monitor-sidebar">
						<h3>🤖 监控 AI 助手</h3>
						<p style="font-size: 13px; color: #66bb6a; margin-bottom: 15px;">
							💡 提示:问我"图片里是什么",我会自动分析监控画面
						</p>
						<div class="chat-container">
							<div class="chat-messages" id="monitorChatMessages">
								<div class="chat-message assistant">
									<div class="chat-message-content">
										你好！我是监控 AI 助手。我可以帮你分析监控画面中的植物状态，提供专业的观察建议。有什么我可以帮你的吗？
									</div>
								</div>
							</div>
							<div class="chat-input-container">
								<!-- 图片导入提示 - 完整一行 -->
								<div id="monitorImagePreview" style="display: none;">
									<div
										style="width: 100%; padding: 10px 15px; background: linear-gradient(135deg, #c8e6c9, #a5d6a7); border-radius: 8px; display: flex; align-items: center; justify-content: space-between; box-sizing: border-box;">
										<span style="color: #2e7d32; font-weight: 600; font-size: 14px;">
											✓ 图片已导入
										</span>
										<button onclick="removeMonitorImage()"
											style="background: #ef5350; color: white; border: none; padding: 4px 12px; border-radius: 6px; cursor: pointer; font-size: 13px; font-weight: 600;">
											删除
										</button>
									</div>
								</div>

								<!-- 输入区域 - 完整一行 -->
								<div style="display: flex; gap: 12px; align-items: center; width: 100%;">
									<!-- 图片上传按钮 -->
									<button onclick="document.getElementById('monitorImageInput').click()" title="上传图片"
										style="padding: 14px 16px; background: linear-gradient(135deg, #81c784, #66bb6a); color: white; border: none; border-radius: 10px; cursor: pointer; font-size: 20px; transition: all 0.3s; flex-shrink: 0;">
										📷
									</button>
									<input type="file" id="monitorImageInput" accept="image/*" style="display: none;"
										onchange="previewMonitorImage(event)">

									<input type="text" id="monitorChatInput" placeholder="输入问题或上传图片..."
										style="flex: 1;">
									<button id="monitorChatSendBtn">发送</button>
								</div>
							</div>
						</div>
					</div>
				</div>
			</div>

			<!-- 植物状态总结 -->
			<div id="summary" class="content-section">
				<h2 class="section-title">
					<span>📝</span>
					植物状态总结
				</h2>

				<div class="summary-tabs">
					<div class="summary-tab active" data-summary="daily">
						📅 每日总结
					</div>
					<div class="summary-tab" data-summary="weekly">
						📈 每周总结
					</div>
				</div>

				<!-- 每日总结 -->
				<div id="dailySummary" class="summary-content active">
					<h3>📅 每日植物状态总结</h3>
					<p style="color: #66bb6a; margin-bottom: 20px;">AI 将根据今日的设备数据生成专业的植物状态分析报告</p>
					<button id="generateDailyBtn" class="generate-btn">生成今日总结</button>
					<button id="exportDailyBtn" class="export-btn" style="display: none;">📥 导出为 Markdown</button>
					<div id="dailySummaryContent">
						<div style="text-align: center; padding: 60px; color: #66bb6a;">
							<div style="font-size: 80px; margin-bottom: 20px;">📊</div>
							<p style="font-size: 16px;">点击上方按钮生成今日总结</p>
						</div>
					</div>
				</div>

				<!-- 每周总结 -->
				<div id="weeklySummary" class="summary-content">
					<h3>📈 每周植物状态总结</h3>
					<p style="color: #66bb6a; margin-bottom: 20px;">AI 将根据本周的数据统计生成趋势分析和养护建议</p>
					<button id="generateWeeklyBtn" class="generate-btn">生成本周总结</button>
					<button id="exportWeeklyBtn" class="export-btn" style="display: none;">📥 导出为 Markdown</button>
					<div id="weeklySummaryContent">
						<div style="text-align: center; padding: 60px; color: #66bb6a;">
							<div style="font-size: 80px; margin-bottom: 20px;">📈</div>
							<p style="font-size: 16px;">点击上方按钮生成本周总结</p>
						</div>
					</div>
				</div>
			</div>

			<!-- 生长记录 -->
			<div id="records" class="content-section">
				<h2 class="section-title">
					<span>📖</span>
					生长记录
				</h2>
				<div class="growth-records">
					<div class="growth-records-header">
						<h3>我的生长记录</h3>
						<button id="addRecordBtn" class="add-record-btn">➕ 添加记录</button>
					</div>
					<div id="growthRecords">
						<div style="text-align: center; padding: 40px; color: #66bb6a;">
							<div style="font-size: 60px; margin-bottom: 15px;">📖</div>
							<p>暂无生长记录，点击上方按钮添加第一条记录吧！</p>
						</div>
					</div>
				</div>
			</div>

			<!-- AI 助手 -->
			<div id="chat" class="content-section">
				<h2 class="section-title">
					<span>💬</span>
					AI 助手
				</h2>
				<div
					style="background: linear-gradient(135deg, #ffffff 0%, #f1f8e9 100%); padding: 30px; border-radius: 15px; box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1); border: 2px solid #c8e6c9;">
					<h3 style="color: #2e7d32; margin-bottom: 10px;">🤖 植物养护专家</h3>
					<p style="color: #66bb6a; margin-bottom: 20px;">有任何关于植物养护的问题，随时问我！</p>
					<div class="chat-container">
						<div class="chat-messages" id="chatMessages">
							<div class="chat-message assistant">
								<div class="chat-message-content">
									你好！我是植物养护 AI 助手。我可以帮你解答关于植物养护的问题，提供专业的建议。有什么我可以帮你的吗？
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

			<!-- 个人中心 -->
			<div id="profile" class="content-section">
				<h2 class="section-title">
					<span>👤</span>
					个人中心
				</h2>


				<div class="profile-info">
					<div class="profile-avatar" id="profileAvatar"
						onclick="document.getElementById('avatarInput').click()">
						Z
						<input type="file" id="avatarInput" accept="image/*">
					</div>
					<div class="profile-details">
						<h3>zjr</h3>
						<p>🌟 高级植物管家 | 账号ID: 456481</p>
					</div>
				</div>

				<div class="profile-settings">
					<div class="setting-item" onclick="openPasswordModal()">
						<h4>🔒 修改密码</h4>
						<p>更改您的账户密码以保护账户安全</p>
					</div>
					<div class="setting-item" onclick="openAddPlantModal()">
						<h4>🌱 添加植物</h4>
						<p>记录新的植物信息和种植日期</p>
					</div>
					<div class="setting-item" onclick="openAboutModal()">
						<h4>ℹ️ 关于我们</h4>
						<p>了解植物管家系统的更多信息</p>
					</div>
				</div>
				<!-- 👇👇👇 在这里添加植物列表区域 -->
				<div class="my-plants-section">
					<div class="section-header">
						<h3>🌿 我的植物</h3>
						<span class="plant-count" id="plantCount">共 0 株</span>
					</div>
					<div id="myPlantsList" class="plants-grid">
						<!-- 这里动态生成植物卡片 -->
					</div>
				</div>
				<!-- 👆👆👆 添加结束 -->
			</div>


			<!-- 修改密码弹窗 -->
			<div id="passwordModal" class="modal">
				<div class="modal-content">
					<div class="modal-header">
						<h3>🔒 修改密码</h3>
						<button class="modal-close" onclick="closeModal('passwordModal')">×</button>
					</div>
					<div class="modal-body">
						<div class="form-group">
							<label>当前密码</label>
							<input type="password" id="currentPassword" placeholder="请输入当前密码">
						</div>
						<div class="form-group">
							<label>新密码</label>
							<input type="password" id="newPassword" placeholder="请输入新密码（至少6位）">
						</div>
						<div class="form-group">
							<label>确认新密码</label>
							<input type="password" id="confirmPassword" placeholder="请再次输入新密码">
						</div>
					</div>
					<div class="modal-footer">
						<button class="btn-secondary" onclick="closeModal('passwordModal')">取消</button>
						<button class="btn-primary" onclick="changePassword()">确认修改</button>
					</div>
				</div>
			</div>

			<!-- 添加植物弹窗 -->
			<div id="addPlantModal" class="modal">
				<div class="modal-content">
					<div class="modal-header">
						<h3>🌱 添加植物</h3>
						<button class="modal-close" onclick="closeModal('addPlantModal')">×</button>
					</div>
					<div class="modal-body">
						<div class="form-group">
							<label>植物名称 *</label>
							<input type="text" id="plantName" placeholder="例如：绿萝">
						</div>
						<div class="form-group">
							<label>植物种类 *</label>
							<select id="plantType">
								<option value="">请选择</option>
								<option value="观叶植物">观叶植物</option>
								<option value="观花植物">观花植物</option>
								<option value="多肉植物">多肉植物</option>
								<option value="蔬菜">蔬菜</option>
								<option value="水果">水果</option>
								<option value="其他">其他</option>
							</select>
						</div>
						<div class="form-group">
							<label>种植日期 *</label>
							<input type="date" id="plantDate">
						</div>
						<div class="form-group">
							<label>备注</label>
							<textarea id="plantNotes" placeholder="记录一些特殊信息..."></textarea>
						</div>
					</div>
					<div class="modal-footer">
						<button class="btn-secondary" onclick="closeModal('addPlantModal')">取消</button>
						<button class="btn-primary" onclick="addPlant()">添加</button>
					</div>
				</div>
			</div>
			<!-- 添加记录弹窗 -->
			<div id="addRecordModal" class="modal">
				<div class="modal-content">
					<div class="modal-header">
						<h3>📝 添加生长记录</h3>
						<button class="modal-close" onclick="closeModal('addRecordModal')">×</button>
					</div>
					<div class="modal-body">
						<div class="form-group">
							<label>记录日期 *</label>
							<input type="date" id="recordDate" class="form-input" required>
						</div>

						<div class="form-group">
							<label>生长状态</label>
							<select id="recordStatus" class="form-input">
								<option value="健康">健康</option>
								<option value="良好">良好</option>
								<option value="一般">一般</option>
								<option value="需要关注">需要关注</option>
							</select>
						</div>

						<!-- 👇👇👇 添加照片上传区域 -->
						<div class="form-group">
							<label>📷 添加照片（可选）</label>
							<div class="photo-upload-area"
								onclick="document.getElementById('recordPhotoInput').click()">
								<div id="photoPreview" class="photo-preview">
									<div class="upload-placeholder">
										<span style="font-size: 48px;">📸</span>
										<p>点击上传植物照片</p>
										<p style="font-size: 12px; color: #999;">支持 JPG、PNG 格式</p>
									</div>
								</div>
								<input type="file" id="recordPhotoInput" accept="image/*" style="display: none;"
									onchange="previewRecordPhoto(event)">
							</div>
							<button type="button" class="btn-remove-photo" id="removePhotoBtn" style="display: none;"
								onclick="removeRecordPhoto(event)">
								🗑️ 移除照片
							</button>
						</div>
						<!-- 👆👆👆 照片上传区域结束 -->

						<!-- 👇👇👇 添加这个记录内容输入框 -->
						<div class="form-group">
							<label>记录内容 *</label>
							<textarea id="recordContent" class="form-input" rows="3"
								placeholder="记录植物的生长情况、施肥、浇水等信息..."></textarea>
						</div>
					</div>
					<div class="modal-footer">
						<button class="btn-secondary" onclick="closeModal('addRecordModal')">取消</button>
						<button class="btn-primary" onclick="saveGrowthRecord()">保存记录</button>
					</div>
				</div>
			</div>

			<!-- 关于我们弹窗 -->
			<div id="aboutModal" class="modal">
				<div class="modal-content">
					<div class="modal-header">
						<h3>ℹ️ 关于植物管家系统</h3>
						<button class="modal-close" onclick="closeModal('aboutModal')">×</button>
					</div>
					<div class="modal-body">
						<div style="text-align: center; padding: 20px;">
							<div style="font-size: 80px; margin-bottom: 20px;">🌱</div>
							<h3 style="color: #2e7d32; margin-bottom: 15px;">植物管家系统 v1.0</h3>
							<p style="color: #66bb6a; line-height: 1.8; margin-bottom: 20px;">
								一个智能的植物养护管理系统，集成了实时监测、AI 分析、生长记录等功能，
								帮助您更好地照顾您的植物。
							</p>
							<div
								style="background: linear-gradient(135deg, #e8f5e9, #c8e6c9); padding: 20px; border-radius: 12px; border: 2px solid #a5d6a7;">
								<p style="color: #2e7d32; font-weight: 600; margin-bottom: 10px;">核心功能</p>
								<p style="color: #1b5e20; font-size: 14px; line-height: 1.8;">
									✅ 实时设备数据监测<br>
									✅ 24小时数据趋势图表<br>
									✅ AI 智能分析与建议<br>
									✅ 监控画面集成<br>
									✅ 生长记录管理<br>
									✅ 每日/每周总结报告
								</p>
							</div>
						</div>
					</div>
					<div class="modal-footer">
						<button class="btn-primary" onclick="closeModal('aboutModal')">知道了</button>
					</div>
				</div>
			</div>

			<!-- 👇👇👇 添加植物百科确认弹窗 -->
			<div id="plantEncyclopediaModal" class="modal">
				<div class="modal-content" style="max-width: 500px;">
					<div class="modal-header">
						<h3>📚 植物百科</h3>
						<button class="modal-close" onclick="closeModal('plantEncyclopediaModal')">×</button>
					</div>
					<div class="modal-body">
						<p style="margin-bottom: 20px; color: #666; font-size: 15px;">
							是否需要 AI 为您生成 <strong style="color: #2e7d32;" id="selectedPlantName"></strong> 的百科介绍?
						</p>
						<div
							style="display: flex; gap: 10px; align-items: center; padding: 15px; background: #f5f5f5; border-radius: 8px;">
							<input type="checkbox" id="generateEncyclopedia" checked
								style="width: 18px; height: 18px; cursor: pointer;">
							<label for="generateEncyclopedia" style="cursor: pointer; font-size: 14px;">生成 100
								字植物介绍</label>
						</div>
					</div>
					<div class="modal-footer">
						<button class="btn-secondary" onclick="closeModal('plantEncyclopediaModal')">取消</button>
						<button class="btn-primary" onclick="confirmGenerateEncyclopedia()">确认</button>
					</div>
				</div>
			</div>

			<!-- 👇👇👇 添加植物详情弹窗 -->
			<div id="plantDetailModal" class="modal">
				<div class="modal-content" style="max-width: 600px;">
					<div class="modal-header">
						<h3 id="plantDetailName">🌿 植物详情</h3>
						<button class="modal-close" onclick="closeModal('plantDetailModal')">×</button>
					</div>
					<div class="modal-body">
						<div class="plant-detail-info">
							<div class="detail-item">
								<strong>🌱 植物名称</strong>
								<span id="detailPlantName"></span>
							</div>
							<div class="detail-item">
								<strong>🏷️ 植物类型</strong>
								<span id="detailPlantType"></span>
							</div>
							<div class="detail-item">
								<strong>📅 添加时间</strong>
								<span id="detailAddTime"></span>
							</div>
							<div class="detail-item" id="encyclopediaSection" style="display: none;">
								<strong>📚 植物百科</strong>
								<div id="encyclopediaContent">
									正在生成中...
								</div>
							</div>
						</div>
					</div>
					<div class="modal-footer">
						<button class="btn-danger" onclick="deletePlant()">🗑️ 删除植物</button>
						<button class="btn-secondary" onclick="closeModal('plantDetailModal')">关闭</button>
					</div>
				</div>
			</div>

			<!-- 👇👇👇 添加照片查看弹窗 -->
			<div id="photoViewerModal" class="photo-viewer-modal" onclick="closePhotoViewer()">
				<div class="photo-viewer-content" onclick="event.stopPropagation()">
					<button class="photo-viewer-close" onclick="closePhotoViewer()">×</button>
					<img id="photoViewerImage" src="" alt="植物照片">
				</div>
			</div>

			<!-- 引入 Chart.js -->
			<script src="https://cdn.jsdelivr.net/npm/chart.js@4.4.0/dist/chart.umd.min.js"></script>

			<!-- 星火 AI SDK -->
			<script>
				class SparkAPI {
					constructor(appId, apiKey, apiSecret) {
						this.appId = appId;
						this.apiKey = apiKey;
						this.apiSecret = apiSecret;
						this.domain = 'generalv3.5';
					}

					async chat(messages, onChunk, onComplete, onError) {
						try {
							const url = await this.getWebSocketUrl();
							const ws = new WebSocket(url);

							let fullText = '';

							ws.onopen = () => {
								const params = {
									header: {
										app_id: this.appId,
										uid: 'user_' + Date.now()
									},
									parameter: {
										chat: {
											domain: this.domain,
											temperature: 0.8,
											max_tokens: 2048
										}
									},
									payload: {
										message: {
											text: messages
										}
									}
								};
								ws.send(JSON.stringify(params));
							};

							ws.onmessage = (event) => {
								const data = JSON.parse(event.data);

								if (data.header.code !== 0) {
									onError(new Error(data.header.message));
									ws.close();
									return;
								}

								const choices = data.payload?.choices?.text;
								if (choices && choices.length > 0) {
									const content = choices[0].content;
									fullText += content;
									onChunk(content);
								}

								if (data.header.status === 2) {
									const usage = data.payload?.usage?.text;
									onComplete(fullText, usage);
									ws.close();
								}
							};

							ws.onerror = (error) => {
								onError(error);
							};

						} catch (error) {
							onError(error);
						}
					}

					async getWebSocketUrl() {
						const host = 'spark-api.xf-yun.com';
						const path = '/v3.5/chat';
						const date = new Date().toUTCString();

						const signatureOrigin = `host: ${host}\ndate: ${date}\nGET ${path} HTTP/1.1`;
						const signature = await this.hmacSHA256(signatureOrigin, this.apiSecret);
						const authorizationOrigin =
							`api_key="${this.apiKey}", algorithm="hmac-sha256", headers="host date request-line", signature="${signature}"`;
						const authorization = btoa(authorizationOrigin);

						return `wss://${host}${path}?authorization=${authorization}&date=${encodeURIComponent(date)}&host=${host}`;
					}

					async hmacSHA256(message, secret) {
						const encoder = new TextEncoder();
						const keyData = encoder.encode(secret);
						const messageData = encoder.encode(message);

						const key = await crypto.subtle.importKey(
							'raw',
							keyData, {
								name: 'HMAC',
								hash: 'SHA-256'
							},
							false,
							['sign']
						);

						const signature = await crypto.subtle.sign('HMAC', key, messageData);
						return btoa(String.fromCharCode(...new Uint8Array(signature)));
					}
				}
			</script>

			<script>
				// ==================== 初始化 AI ====================
				const appId = '7db01abe';
				const apiKey = '83bd277fec97303f09e4e8e8c9f935c1';
				const apiSecret = 'ZWE2NjJkNGI3MGM3MTAxYzcxNmVmNWZi';
				const spark = new SparkAPI(appId, apiKey, apiSecret);

				// ==================== 导航切换功能 ====================
				const menuLinks = document.querySelectorAll('.sidebar-menu a');
				const contentSections = document.querySelectorAll('.content-section');

				menuLinks.forEach(link => {
					link.addEventListener('click', function(e) {
						e.preventDefault();

						menuLinks.forEach(l => l.classList.remove('active'));
						this.classList.add('active');

						const sectionId = this.getAttribute('data-section');
						contentSections.forEach(section => {
							section.classList.remove('active');
							if (section.id === sectionId) {
								section.classList.add('active');
							}
						});
					});
				});

				// ==================== 弹窗功能 ====================
				function openPasswordModal() {
					document.getElementById('passwordModal').classList.add('active');
				}

				function openAddPlantModal() {
					document.getElementById('addPlantModal').classList.add('active');
					document.getElementById('plantDate').valueAsDate = new Date();
				}

				function openAboutModal() {
					document.getElementById('aboutModal').classList.add('active');
				}

				function closeModal(modalId) {
					document.getElementById(modalId).classList.remove('active');
				}

				// 点击弹窗外部关闭
				document.querySelectorAll('.modal').forEach(modal => {
					modal.addEventListener('click', function(e) {
						if (e.target === this) {
							this.classList.remove('active');
						}
					});
				});

				// ==================== 修改密码功能 ====================
				function changePassword() {
					const currentPassword = document.getElementById('currentPassword').value;
					const newPassword = document.getElementById('newPassword').value;
					const confirmPassword = document.getElementById('confirmPassword').value;

					if (!currentPassword || !newPassword || !confirmPassword) {
						alert('请填写所有字段');
						return;
					}

					if (newPassword.length < 6) {
						alert('新密码至少需要6位');
						return;
					}

					if (newPassword !== confirmPassword) {
						alert('两次输入的新密码不一致');
						return;
					}

					// 这里应该调用后端 API 修改密码
					alert('密码修改成功！');
					closeModal('passwordModal');

					// 清空表单
					document.getElementById('currentPassword').value = '';
					document.getElementById('newPassword').value = '';
					document.getElementById('confirmPassword').value = '';
				}

				// ==================== 添加植物功能 ====================
				let myPlants = JSON.parse(localStorage.getItem('myPlants') || '[]');
				let currentSelectedPlant = null;

				function addPlant() {
					const plantName = document.getElementById('plantName').value.trim();
					const plantType = document.getElementById('plantType').value;
					const plantDate = document.getElementById('plantDate').value;
					const plantNotes = document.getElementById('plantNotes').value;

					if (!plantName || !plantType || !plantDate) {
						alert('请填写必填字段（带 * 的字段）');
						return;
					}

					// 创建植物对象
					const newPlant = {
						id: Date.now(),
						name: plantName,
						type: plantType,
						date: plantDate,
						notes: plantNotes,
						addTime: new Date().toLocaleString('zh-CN'),
						hasEncyclopedia: false,
						encyclopedia: ''
					};

					// 保存到列表
					myPlants.push(newPlant);
					localStorage.setItem('myPlants', JSON.stringify(myPlants));

					alert(`植物 "${plantName}" 添加成功！`);
					closeModal('addPlantModal');

					// 清空表单
					document.getElementById('plantName').value = '';
					document.getElementById('plantType').value = '';
					document.getElementById('plantDate').value = '';
					document.getElementById('plantNotes').value = '';

					// 刷新列表
					displayMyPlants();
				}
				// ==================== 头像上传功能 ====================
				document.getElementById('avatarInput').addEventListener('change', function(e) {
					const file = e.target.files[0];
					if (file) {
						const reader = new FileReader();
						reader.onload = function(event) {
							const avatar = document.getElementById('profileAvatar');
							avatar.style.backgroundImage = `url(${event.target.result})`;
							avatar.style.backgroundSize = 'cover';
							avatar.style.backgroundPosition = 'center';
							avatar.textContent = '';
						};
						reader.readAsDataURL(file);
					}
				});

				// ==================== OneNET 设备数据获取 ====================
				const PRODUCT_ID = '1crU6n8kTP';
				const DEVICE_NAME = 'guard';
				const AUTHORIZATION =
					'version=2022-05-01&res=userid%2F456481&et=2133132981&method=sha1&sign=SyZ%2BcHKJuL3NBCwQZd1720lYw1E%3D';

				let latestDeviceData = [];
				let historicalData = {};
				let charts = {};

				// 获取单位
				function getUnit(identifier) {
					const units = {
						'Carbon': ' ppm',
						'humi': ' %RH',
						'hyetal': ' mm',
						'light_intensity': ' lux',
						'temp': ' °C',
						'turbidity': ' NTU'
					};
					return units[identifier] || '';
				}

				// 获取图标
				function getIcon(identifier) {
					const icons = {
						'Carbon': '💨',
						'humi': '💧',
						'hyetal': '🌧️',
						'light_intensity': '☀️',
						'temp': '🌡️',
						'turbidity': '🌊',
						'close': '☂️',
						'pump': '⚙️',
						'rain': '🌤️'
					};
					return icons[identifier] || '📊';
				}

				// 检查阈值
				function checkThreshold(identifier, value) {
					const thresholds = {
						'temp': {
							min: 15,
							max: 30,
							unit: '°C'
						},
						'humi': {
							min: 40,
							max: 80,
							unit: '%RH'
						},
						'light_intensity': {
							min: 100,
							max: 50000,
							unit: 'lux'
						},
						'Carbon': {
							min: 300,
							max: 1000,
							unit: 'ppm'
						},
						'turbidity': {
							min: 0,
							max: 50,
							unit: 'NTU'
						}
					};

					const threshold = thresholds[identifier];
					if (!threshold) return null;

					const numValue = parseFloat(value);
					if (numValue < threshold.min) {
						return {
							status: 'low',
							message: `偏低（建议范围：${threshold.min}-${threshold.max}${threshold.unit}）`
						};
					} else if (numValue > threshold.max) {
						return {
							status: 'high',
							message: `偏高（建议范围：${threshold.min}-${threshold.max}${threshold.unit}）`
						};
					} else {
						return {
							status: 'normal',
							message: `正常（${threshold.min}-${threshold.max}${threshold.unit}）`
						};
					}
				}

				// 获取最新设备数据
				async function fetchDeviceData() {
					const refreshBtn = document.getElementById('refreshDataBtn');
					refreshBtn.disabled = true;
					refreshBtn.textContent = '正在获取数据...';

					try {
						const response = await fetch(
							`https://iot-api.heclouds.com/thingmodel/query-device-property?product_id=${PRODUCT_ID}&device_name=${DEVICE_NAME}`, {
								method: 'GET',
								headers: {
									'Accept': 'application/json',
									'authorization': AUTHORIZATION
								}
							});

						const result = await response.json();

						if (result.code === 0 && result.data) {
							latestDeviceData = result.data;
							displayDeviceData(result.data);

							// 获取历史数据
							await fetchHistoricalData();
						} else {
							throw new Error(result.msg || '获取数据失败');
						}
					} catch (error) {
						console.error('获取设备数据失败:', error);
						alert('获取设备数据失败: ' + error.message);
					} finally {
						refreshBtn.disabled = false;
						refreshBtn.textContent = '刷新设备数据';
					}
				}

				// 获取历史数据
				async function fetchHistoricalData() {
					const endTime = Date.now();
					const startTime = endTime - (24 * 60 * 60 * 1000); // 24小时前

					const identifiers = ['Carbon', 'temp', 'humi', 'hyetal', 'light_intensity', 'turbidity'];

					for (const identifier of identifiers) {
						try {
							const response = await fetch(
								`https://iot-api.heclouds.com/thingmodel/query-device-property-history?product_id=${PRODUCT_ID}&device_name=${DEVICE_NAME}&identifier=${identifier}&start_time=${startTime}&end_time=${endTime}&limit=100`, {
									method: 'GET',
									headers: {
										'Accept': 'application/json',
										'authorization': AUTHORIZATION
									}
								});

							const result = await response.json();

							if (result.code === 0 && result.data && result.data.list) {
								historicalData[identifier] = result.data.list.map(item => ({
									time: new Date(item.time),
									value: parseFloat(item.value)
								})).sort((a, b) => a.time - b.time);
							}
						} catch (error) {
							console.error(`获取 ${identifier} 历史数据失败:`, error);
						}
					}
				}

				// 显示设备数据
				function displayDeviceData(data) {
					const grid = document.getElementById('deviceDataGrid');
					grid.innerHTML = '';

					// 分组显示：传感器数据和控制设备
					const sensors = data.filter(item => !['close', 'pump', 'rain'].includes(item.identifier));
					const controls = data.filter(item => ['close', 'pump', 'rain'].includes(item.identifier));

					// 显示传感器数据（带图表）
					sensors.forEach(item => {
						const container = document.createElement('div');
						container.className = 'data-with-chart';

						// 数据卡片
						const cardWrapper = document.createElement('div');
						cardWrapper.className = 'data-card-wrapper';

						const card = document.createElement('div');
						card.className = 'data-card';

						const icon = document.createElement('span');
						icon.className = 'icon';
						icon.textContent = getIcon(item.identifier);

						const label = document.createElement('div');
						label.className = 'label';
						label.textContent = item.name;

						const value = document.createElement('div');
						value.className = 'value';
						value.textContent = item.value + getUnit(item.identifier);

						card.appendChild(icon);
						card.appendChild(label);
						card.appendChild(value);

						// 阈值检查
						const thresholdCheck = checkThreshold(item.identifier, item.value);
						if (thresholdCheck) {
							const thresholdInfo = document.createElement('div');
							thresholdInfo.className = 'threshold-info';
							if (thresholdCheck.status === 'normal') {
								thresholdInfo.classList.add('threshold-normal');
							}
							thresholdInfo.textContent = thresholdCheck.message;
							card.appendChild(thresholdInfo);
						}

						cardWrapper.appendChild(card);
						container.appendChild(cardWrapper);

						// 图表容器
						const chartContainer = document.createElement('div');
						chartContainer.className = 'chart-container';

						const chartHeader = document.createElement('div');
						chartHeader.className = 'chart-header';

						const chartTitle = document.createElement('div');
						chartTitle.className = 'chart-title';
						chartTitle.textContent = `${item.name} - 24小时趋势`;

						const chartControls = document.createElement('div');
						chartControls.className = 'chart-controls';

						const timeRange = document.createElement('span');
						timeRange.className = 'time-range';
						timeRange.textContent = '24h';

						const refreshChartBtn = document.createElement('button');
						refreshChartBtn.className = 'chart-btn';
						refreshChartBtn.textContent = '🔄 刷新';
						refreshChartBtn.onclick = () => updateChart(item.identifier);

						chartControls.appendChild(timeRange);
						chartControls.appendChild(refreshChartBtn);

						chartHeader.appendChild(chartTitle);
						chartHeader.appendChild(chartControls);

						const chartCanvas = document.createElement('div');
						chartCanvas.className = 'chart-canvas';

						const canvas = document.createElement('canvas');
						canvas.id = `chart-${item.identifier}`;

						chartCanvas.appendChild(canvas);
						chartContainer.appendChild(chartHeader);
						chartContainer.appendChild(chartCanvas);

						container.appendChild(chartContainer);
						grid.appendChild(container);

						// 创建图表
						createChart(item.identifier, item.name);
					});

					// 显示控制设备状态
					if (controls.length > 0) {
						const controlGrid = document.createElement('div');
						controlGrid.className = 'data-grid';
						controlGrid.style.marginTop = '20px';

						controls.forEach(item => {
							const card = document.createElement('div');
							card.className = 'data-card';

							let statusClass = '';
							let displayValue = item.value;

							if (item.identifier === 'close') {
								statusClass = item.value === '1' ? 'status-on' : 'status-off';
								displayValue = item.value === '1' ? '已开启' : '已关闭';
							} else if (item.identifier === 'pump') {
								statusClass = item.value === '1' ? 'status-on' : 'status-off';
								displayValue = item.value === '1' ? '运行中' : '已关闭';
							} else if (item.identifier === 'rain') {
								statusClass = item.value === '1' ? 'status-rain' : 'status-clear';
								displayValue = item.value === '1' ? '有雨' : '无雨';
							}

							card.classList.add(statusClass);

							const icon = document.createElement('span');
							icon.className = 'icon';
							icon.textContent = getIcon(item.identifier);

							const label = document.createElement('div');
							label.className = 'label';
							label.textContent = item.name;

							const value = document.createElement('div');
							value.className = 'value';
							value.textContent = displayValue;

							card.appendChild(icon);
							card.appendChild(label);
							card.appendChild(value);

							controlGrid.appendChild(card);
						});

						grid.appendChild(controlGrid);
					}
				}

				// 创建图表
				function createChart(identifier, name) {
					const canvas = document.getElementById(`chart-${identifier}`);
					if (!canvas) return;

					const ctx = canvas.getContext('2d');

					// 销毁旧图表
					if (charts[identifier]) {
						charts[identifier].destroy();
					}

					const histData = historicalData[identifier] || [];

					// 如果没有历史数据，显示当前值
					let labels = [];
					let values = [];

					if (histData.length > 0) {
						labels = histData.map(d => d.time.toLocaleTimeString('zh-CN', {
							hour: '2-digit',
							minute: '2-digit'
						}));
						values = histData.map(d => d.value);
					} else {
						// 使用当前值创建一个点
						const currentItem = latestDeviceData.find(item => item.identifier === identifier);
						if (currentItem) {
							labels = ['当前'];
							values = [parseFloat(currentItem.value)];
						}
					}

					charts[identifier] = new Chart(ctx, {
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
								pointHoverRadius: 5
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
									mode: 'index',
									intersect: false,
									backgroundColor: 'rgba(46, 125, 50, 0.9)',
									titleColor: '#fff',
									bodyColor: '#fff',
									borderColor: '#c8e6c9',
									borderWidth: 1
								}
							},
							scales: {
								x: {
									display: true,
									grid: {
										display: false
									},
									ticks: {
										maxRotation: 45,
										minRotation: 45,
										maxTicksLimit: 8
									}
								},
								y: {
									display: true,
									grid: {
										color: 'rgba(200, 230, 201, 0.3)'
									},
									ticks: {
										callback: function(value) {
											return value + getUnit(identifier);
										}
									}
								}
							},
							interaction: {
								mode: 'nearest',
								axis: 'x',
								intersect: false
							}
						}
					});
				}

				// 更新图表
				async function updateChart(identifier) {
					await fetchHistoricalData();
					const item = latestDeviceData.find(d => d.identifier === identifier);
					if (item) {
						createChart(identifier, item.name);
					}
				}

				// 刷新按钮事件
				document.getElementById('refreshDataBtn').addEventListener('click', fetchDeviceData);

				// ==================== 监控AI助手功能（使用百度看图识万物） ====================
				const monitorChatMessages = document.getElementById('monitorChatMessages');
				const monitorChatInput = document.getElementById('monitorChatInput');
				const monitorChatSendBtn = document.getElementById('monitorChatSendBtn');

				function addMonitorChatMessage(role, content) {
					const messageDiv = document.createElement('div');
					messageDiv.className = `chat-message ${role}`;

					const contentDiv = document.createElement('div');
					contentDiv.className = 'chat-message-content';
					contentDiv.innerHTML = content; // 改用innerHTML支持换行

					messageDiv.appendChild(contentDiv);
					monitorChatMessages.appendChild(messageDiv);

					monitorChatMessages.scrollTop = monitorChatMessages.scrollHeight;
				}

				function addMonitorTypingIndicator() {
					const messageDiv = document.createElement('div');
					messageDiv.className = 'chat-message assistant';
					messageDiv.id = 'monitor-typing-indicator';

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
					monitorChatMessages.appendChild(messageDiv);

					monitorChatMessages.scrollTop = monitorChatMessages.scrollHeight;
				}

				function removeMonitorTypingIndicator() {
					const indicator = document.getElementById('monitor-typing-indicator');
					if (indicator) {
						indicator.remove();
					}
				}

				// ==================== 新增：监控AI助手图片上传功能 ====================
				let monitorUploadedImage = null;

				// 预览上传的图片
				function previewMonitorImage(event) {
					const file = event.target.files[0];
					if (!file) return;

					// 检查文件大小（限制为 5MB）
					if (file.size > 5 * 1024 * 1024) {
						alert('图片大小不能超过 5MB');
						return;
					}

					const reader = new FileReader();
					reader.onload = function(e) {
						monitorUploadedImage = e.target.result;

						// 显示提示条（使用 block 而不是 flex）
						document.getElementById('monitorImagePreview').style.display = 'block';
					};
					reader.readAsDataURL(file);
				}
				// 移除上传的图片
				function removeMonitorImage() {
					monitorUploadedImage = null;
					document.getElementById('monitorImageInput').value = '';
					document.getElementById('monitorImagePreview').style.display = 'none';
				}
				// 修改后的 sendMonitorChatMessage 函数
				async function sendMonitorChatMessage() {
					const userMessage = monitorChatInput.value.trim();

					// 修改：检查是否有文字或图片
					if (!userMessage && !monitorUploadedImage) {
						alert('请输入问题或上传图片');
						return;
					}

					// 新增：构建消息内容（支持图片显示）
					let messageContent = '';
					let hasImage = false;

					if (monitorUploadedImage) {
						hasImage = true;
						messageContent = `
            <div style="margin-bottom: 8px;">
                <img src="${monitorUploadedImage}" style="max-width: 200px; border-radius: 8px; border: 2px solid #c8e6c9;">
            </div>
        `;
					}

					if (userMessage) {
						messageContent += userMessage;
					}

					addMonitorChatMessage('user', messageContent);
					monitorChatInput.value = '';

					// 新增：清除图片预览
					const uploadedImageData = monitorUploadedImage;
					removeMonitorImage();

					monitorChatSendBtn.disabled = true;
					monitorChatInput.disabled = true;

					addMonitorTypingIndicator();

					try {
						console.log('📤 发送请求到后端...');

						// 修改：准备请求数据
						const requestData = {
							question: userMessage || '请分析这张图片'
						};

						// 新增：如果有上传的图片，使用上传的图片
						if (hasImage) {
							requestData.image = uploadedImageData.split(',')[1]; // 去掉 data:image/jpeg;base64, 前缀
						} else {
							// 否则使用监控画面
							const monitorFrame = document.getElementById('monitorFrame');
							const iframe = monitorFrame.querySelector('iframe');

							if (!iframe || !iframe.src) {
								alert('请先加载监控画面或上传图片');
								removeMonitorTypingIndicator();
								monitorChatSendBtn.disabled = false;
								monitorChatInput.disabled = false;
								return;
							}

							requestData.url = iframe.src;
						}

						// 调用后端API
						const response = await fetch('http://localhost:3000/api/recognize-anything', {
							method: 'POST',
							headers: {
								'Content-Type': 'application/json'
							},
							body: JSON.stringify(requestData) // 修改：使用新的请求数据格式
						});

						if (!response.ok) {
							throw new Error('请求失败');
						}

						removeMonitorTypingIndicator();

						// 读取流式响应
						const reader = response.body.getReader();
						const decoder = new TextDecoder();

						let fullText = '';
						let baikeInfo = null;
						let searchResults = [];

						while (true) {
							const {
								done,
								value
							} = await reader.read();
							if (done) break;

							const chunk = decoder.decode(value);
							const lines = chunk.split('\n');

							for (const line of lines) {
								if (line.startsWith('data:')) {
									try {
										const json = JSON.parse(line.substring(5));

										if (json.result && json.result.description) {
											fullText += json.result.description;

											const lastMessage = monitorChatMessages.lastElementChild;
											if (lastMessage && lastMessage.classList.contains('assistant') && !lastMessage.id) {
												lastMessage.querySelector('.chat-message-content').textContent = fullText;
											} else {
												const messageDiv = document.createElement('div');
												messageDiv.className = 'chat-message assistant';
												const contentDiv = document.createElement('div');
												contentDiv.className = 'chat-message-content';
												contentDiv.textContent = fullText;
												messageDiv.appendChild(contentDiv);
												monitorChatMessages.appendChild(messageDiv);
											}

											monitorChatMessages.scrollTop = monitorChatMessages.scrollHeight;
										}

										if (json.result && json.result.baike_result) {
											baikeInfo = json.result.baike_result;
										}

										if (json.result && json.result.search_result) {
											searchResults = json.result.search_result;
										}

									} catch (e) {
										console.error('解析JSON失败:', e);
									}
								}
							}
						}

						// 添加百科信息
						if (baikeInfo) {
							let baikeHtml = `
                <div style="margin-top: 15px; padding: 15px; background: rgba(255,255,255,0.9); 
                            border-radius: 10px; border-left: 4px solid #66bb6a;">
                    <p style="font-weight: bold; margin-bottom: 10px;">📚 百科信息</p>
                    ${baikeInfo.image_url ? `<img src="${baikeInfo.image_url}" style="max-width: 150px; border-radius: 8px; margin-bottom: 10px;">` : ''}
                    <p style="margin: 5px 0;"><strong>${baikeInfo.baike_title}</strong></p>
                    <p style="font-size: 13px; color: #666; line-height: 1.6;">${baikeInfo.baike_abstract || baikeInfo.baike_desc}</p>
                    <a href="${baikeInfo.baike_url}" target="_blank" style="color: #66bb6a; font-size: 13px;">查看详情 →</a>
                </div>
            `;

							const lastMessage = monitorChatMessages.lastElementChild;
							if (lastMessage && lastMessage.classList.contains('assistant')) {
								lastMessage.querySelector('.chat-message-content').innerHTML += baikeHtml;
							}
						}

						// 添加搜索结果
						if (searchResults.length > 0) {
							let searchHtml = `
                <div style="margin-top: 15px; padding: 15px; background: rgba(255,255,255,0.9); 
                            border-radius: 10px; border-left: 4px solid #42a5f5;">
                    <p style="font-weight: bold; margin-bottom: 10px;">🔍 相关搜索</p>
            `;

							searchResults.slice(0, 3).forEach(item => {
								searchHtml += `
                    <p style="margin: 8px 0;">
                        <a href="${item.url}" target="_blank" style="color: #1976d2; font-size: 13px; text-decoration: none;">
                            • ${item.title}
                        </a>
                    </p>
                `;
							});

							searchHtml += '</div>';

							const lastMessage = monitorChatMessages.lastElementChild;
							if (lastMessage && lastMessage.classList.contains('assistant')) {
								lastMessage.querySelector('.chat-message-content').innerHTML += searchHtml;
							}
						}

					} catch (error) {
						removeMonitorTypingIndicator();
						console.error('❌ 识别失败:', error);
						addMonitorChatMessage('system', `抱歉,发生了错误:${error.message}`);
					} finally {
						monitorChatSendBtn.disabled = false;
						monitorChatInput.disabled = false;
						monitorChatInput.focus();
					}
				}

				// ==================== 加载监控功能 ====================
				document.getElementById('loadMonitorBtn').addEventListener('click', function() {
					const url = document.getElementById('monitorUrl').value.trim();

					if (!url) {
						alert('请输入监控网址');
						return;
					}

					const monitorFrame = document.getElementById('monitorFrame');
					monitorFrame.innerHTML =
						`<iframe src="${url}" style="width: 100%; height: 100%; border: none;"></iframe>`;

					// 添加成功提示
					addMonitorChatMessage('system', '✅ 监控已加载，现在可以问我"图片里是什么"了！');
				});

				monitorChatSendBtn.addEventListener('click', sendMonitorChatMessage);

				monitorChatInput.addEventListener('keypress', function(e) {
					if (e.key === 'Enter' && !e.shiftKey) {
						e.preventDefault();
						sendMonitorChatMessage();
					}
				});

				// ==================== 总结标签切换 ====================
				const summaryTabs = document.querySelectorAll('.summary-tab');
				const summaryContents = document.querySelectorAll('.summary-content');

				summaryTabs.forEach(tab => {
					tab.addEventListener('click', function() {
						summaryTabs.forEach(t => t.classList.remove('active'));
						this.classList.add('active');

						const summaryType = this.getAttribute('data-summary');
						summaryContents.forEach(content => {
							content.classList.remove('active');
							if (content.id === summaryType + 'Summary') {
								content.classList.add('active');
							}
						});
					});
				});

				// ==================== 生成每日总结 ====================
				const generateDailyBtn = document.getElementById('generateDailyBtn');
				const dailySummaryContent = document.getElementById('dailySummaryContent');
				const exportDailyBtn = document.getElementById('exportDailyBtn');
				let dailySummaryText = '';

				generateDailyBtn.addEventListener('click', async function() {
					if (!latestDeviceData || latestDeviceData.length === 0) {
						alert('请先刷新设备数据');
						return;
					}

					generateDailyBtn.disabled = true;
					generateDailyBtn.textContent = '生成中...';
					exportDailyBtn.style.display = 'none';

					dailySummaryContent.innerHTML = '<div class="loading">AI 正在分析今日数据</div>';

					let dataText = '今日植物监测数据：\n';
					latestDeviceData.forEach(item => {
						let value = item.value;
						let unit = '';

						switch (item.identifier) {
							case 'Carbon':
								unit = ' ppm';
								break;
							case 'humi':
								unit = ' %RH';
								break;
							case 'hyetal':
								unit = ' mm';
								break;
							case 'light_intensity':
								unit = ' lux';
								break;
							case 'temp':
								unit = ' °C';
								break;
							case 'turbidity':
								unit = ' NTU';
								break;
							case 'close':
								value = value === '1' ? '开启' : '关闭';
								break;
							case 'pump':
								value = value === '1' ? '开启' : '关闭';
								break;
							case 'rain':
								value = value === '1' ? '有雨' : '无雨';
								break;
						}

						dataText += `${item.name}: ${value}${unit}\n`;
					});

					const messages = [{
							role: 'system',
							content: `你是一个专业的植物养护 AI 助手。请根据提供的设备监测数据，生成一份简洁专业的每日植物状态总结报告。

报告应包含：
1. 数据概览：简要总结各项指标的当前状态
2. 健康评估：评估植物的整体健康状况（优秀/良好/一般/需要关注）
3. 关键发现：指出任何异常或需要注意的数据
4. 养护建议：提供2-3条具体的养护建议

请使用专业但易懂的语言，控制在300字以内。`
						},
						{
							role: 'user',
							content: dataText
						}
					];

					dailySummaryText = '';

					spark.chat(
						messages,
						(chunk) => {
							dailySummaryText += chunk;
							dailySummaryContent.innerHTML = `
                        <div class="summary-report">
                            <h4>📊 今日植物状态总结</h4>
                            <p style="white-space: pre-wrap;">${dailySummaryText}</p>
                        </div>
                    `;
						},
						(fullText, usage) => {
							generateDailyBtn.disabled = false;
							generateDailyBtn.textContent = '重新生成今日总结';
							exportDailyBtn.style.display = 'inline-block';

							// 添加统计数据
							const statsHtml = `
                        <div class="summary-stats">
                            ${latestDeviceData.filter(item => ['temp', 'humi', 'light_intensity', 'Carbon'].includes(item.identifier)).map(item => {
                                const unit = getUnit(item.identifier);
                                return `
                                    <div class="stat-item">
                                        <div class="label">${item.name}</div>
                                        <div class="value">${item.value}${unit}</div>
                                    </div>
                                `;
                            }).join('')}
                        </div>
                    `;

							dailySummaryContent.innerHTML += statsHtml;
						},
						(error) => {
							dailySummaryContent.innerHTML = `
                        <div style="text-align: center; padding: 40px; color: #f44336;">
                            <div style="font-size: 60px; margin-bottom: 15px;">⚠️</div>
                            <h3 style="color: #d32f2f;">生成失败</h3>
                            <p>${error.message}</p>
                        </div>
                    `;
							generateDailyBtn.disabled = false;
							generateDailyBtn.textContent = '生成今日总结';
						}
					);
				});

				// 导出每日总结为 Markdown
				exportDailyBtn.addEventListener('click', function() {
					if (!dailySummaryText) {
						alert('请先生成总结');
						return;
					}

					const today = new Date();
					const dateStr =
						`${today.getFullYear()}-${String(today.getMonth() + 1).padStart(2, '0')}-${String(today.getDate()).padStart(2, '0')}`;

					let markdown = `# 植物状态每日总结\n\n`;
					markdown += `**日期**: ${dateStr}\n\n`;
					markdown += `## 📊 监测数据\n\n`;

					latestDeviceData.forEach(item => {
						let value = item.value;
						let unit = '';

						switch (item.identifier) {
							case 'Carbon':
								unit = ' ppm';
								break;
							case 'humi':
								unit = ' %RH';
								break;
							case 'hyetal':
								unit = ' mm';
								break;
							case 'light_intensity':
								unit = ' lux';
								break;
							case 'temp':
								unit = ' °C';
								break;
							case 'turbidity':
								unit = ' NTU';
								break;
							case 'close':
								value = value === '1' ? '开启' : '关闭';
								break;
							case 'pump':
								value = value === '1' ? '开启' : '关闭';
								break;
							case 'rain':
								value = value === '1' ? '有雨' : '无雨';
								break;
						}

						markdown += `- **${item.name}**: ${value}${unit}\n`;
					});

					markdown += `\n## 🤖 AI 分析\n\n`;
					markdown += dailySummaryText;
					markdown += `\n\n---\n*由植物管家系统自动生成*\n`;

					const blob = new Blob([markdown], {
						type: 'text/markdown'
					});
					const url = URL.createObjectURL(blob);
					const a = document.createElement('a');
					a.href = url;
					a.download = `植物状态总结_${dateStr}.md`;
					a.click();
					URL.revokeObjectURL(url);
				});

				// ==================== 生成每周总结 ====================
				const generateWeeklyBtn = document.getElementById('generateWeeklyBtn');
				const weeklySummaryContent = document.getElementById('weeklySummaryContent');
				const exportWeeklyBtn = document.getElementById('exportWeeklyBtn');
				let weeklySummaryText = '';

				generateWeeklyBtn.addEventListener('click', async function() {
					if (!latestDeviceData || latestDeviceData.length === 0) {
						alert('请先刷新设备数据');
						return;
					}

					if (Object.keys(historicalData).length === 0) {
						alert('暂无历史数据，请先刷新设备数据');
						return;
					}

					generateWeeklyBtn.disabled = true;
					generateWeeklyBtn.textContent = '生成中...';
					exportWeeklyBtn.style.display = 'none';

					weeklySummaryContent.innerHTML = '<div class="loading">AI 正在分析本周数据</div>';

					// 计算统计数据
					let statsText = '本周植物监测数据统计（24小时数据）：\n\n';

					const identifiers = ['Carbon', 'temp', 'humi', 'light_intensity', 'turbidity'];
					identifiers.forEach(identifier => {
						const data = historicalData[identifier];
						if (data && data.length > 0) {
							const values = data.map(d => d.value);
							const avg = (values.reduce((a, b) => a + b, 0) / values.length).toFixed(2);
							const max = Math.max(...values).toFixed(2);
							const min = Math.min(...values).toFixed(2);

							const item = latestDeviceData.find(d => d.identifier === identifier);
							const name = item ? item.name : identifier;
							const unit = getUnit(identifier);

							statsText += `${name}:\n`;
							statsText += `  平均值: ${avg}${unit}\n`;
							statsText += `  最大值: ${max}${unit}\n`;
							statsText += `  最小值: ${min}${unit}\n`;
							statsText += `  数据点数: ${values.length}\n\n`;
						}
					});

					const messages = [{
							role: 'system',
							content: `你是一个专业的植物养护 AI 助手。请根据提供的一周监测数据统计，生成一份专业的每周植物状态总结报告。

报告应包含：
1. 数据趋势分析：分析各项指标的变化趋势和稳定性
2. 周度健康评估：评估植物本周的整体健康状况
3. 关键发现：指出数据中的异常波动或值得关注的模式
4. 下周养护计划：提供3-4条具体的养护建议和注意事项

请使用专业但易懂的语言，控制在400字以内。`
						},
						{
							role: 'user',
							content: statsText
						}
					];

					weeklySummaryText = '';

					spark.chat(
						messages,
						(chunk) => {
							weeklySummaryText += chunk;
							weeklySummaryContent.innerHTML = `
                        <div class="summary-report">
                            <h4>📈 本周植物状态总结</h4>
                            <p style="white-space: pre-wrap;">${weeklySummaryText}</p>
                        </div>
                    `;
						},
						(fullText, usage) => {
							generateWeeklyBtn.disabled = false;
							generateWeeklyBtn.textContent = '重新生成本周总结';
							exportWeeklyBtn.style.display = 'inline-block';

							// 添加统计数据
							let statsHtml = '<div class="summary-stats">';

							identifiers.forEach(identifier => {
								const data = historicalData[identifier];
								if (data && data.length > 0) {
									const values = data.map(d => d.value);
									const avg = (values.reduce((a, b) => a + b, 0) / values.length).toFixed(
										2);
									const max = Math.max(...values).toFixed(2);
									const min = Math.min(...values).toFixed(2);

									const item = latestDeviceData.find(d => d.identifier === identifier);
									const name = item ? item.name : identifier;
									const unit = getUnit(identifier);

									statsHtml += `
                                <div class="stat-item">
                                    <div class="label">${name}平均</div>
                                    <div class="value">${avg}${unit}</div>
                                </div>
                                <div class="stat-item">
                                    <div class="label">${name}最大</div>
                                    <div class="value">${max}${unit}</div>
                                </div>
                                <div class="stat-item">
                                    <div class="label">${name}最小</div>
                                    <div class="value">${min}${unit}</div>
                                </div>
                            `;
								}
							});

							statsHtml += '</div>';
							weeklySummaryContent.innerHTML += statsHtml;
						},
						(error) => {
							weeklySummaryContent.innerHTML = `
                        <div style="text-align: center; padding: 40px; color: #f44336;">
                            <div style="font-size: 60px; margin-bottom: 15px;">⚠️</div>
                            <h3 style="color: #d32f2f;">生成失败</h3>
                            <p>${error.message}</p>
                        </div>
                    `;
							generateWeeklyBtn.disabled = false;
							generateWeeklyBtn.textContent = '生成本周总结';
						}
					);
				});

				// 导出每周总结为 Markdown
				exportWeeklyBtn.addEventListener('click', function() {
					if (!weeklySummaryText) {
						alert('请先生成总结');
						return;
					}

					const today = new Date();
					const dateStr =
						`${today.getFullYear()}-${String(today.getMonth() + 1).padStart(2, '0')}-${String(today.getDate()).padStart(2, '0')}`;

					let markdown = `# 植物状态每周总结\n\n`;
					markdown += `**生成日期**: ${dateStr}\n\n`;
					markdown += `## 📊 本周数据统计\n\n`;

					const identifiers = ['Carbon', 'temp', 'humi', 'light_intensity', 'turbidity'];
					identifiers.forEach(identifier => {
						const data = historicalData[identifier];
						if (data && data.length > 0) {
							const values = data.map(d => d.value);
							const avg = (values.reduce((a, b) => a + b, 0) / values.length).toFixed(2);
							const max = Math.max(...values).toFixed(2);
							const min = Math.min(...values).toFixed(2);

							const item = latestDeviceData.find(d => d.identifier === identifier);
							const name = item ? item.name : identifier;
							const unit = getUnit(identifier);

							markdown += `### ${name}\n\n`;
							markdown += `| 指标 | 数值 |\n`;
							markdown += `|------|------|\n`;
							markdown += `| 平均值 | ${avg}${unit} |\n`;
							markdown += `| 最大值 | ${max}${unit} |\n`;
							markdown += `| 最小值 | ${min}${unit} |\n`;
							markdown += `| 数据点数 | ${values.length} |\n\n`;
						}
					});

					markdown += `## 🤖 AI 分析\n\n`;
					markdown += weeklySummaryText;
					markdown += `\n\n---\n*由植物管家系统自动生成*\n`;

					const blob = new Blob([markdown], {
						type: 'text/markdown'
					});
					const url = URL.createObjectURL(blob);
					const a = document.createElement('a');
					a.href = url;
					a.download = `植物状态周报_${dateStr}.md`;
					a.click();
					URL.revokeObjectURL(url);
				});

				// ==================== 生长记录功能 ====================
				let growthRecords = JSON.parse(localStorage.getItem('growthRecords') || '[]');
				let currentRecordPhoto = null; // 👈 添加这个变量存储当前照片


				// 👇👇👇 添加照片预览函数
				function previewRecordPhoto(event) {
					const file = event.target.files[0];
					if (!file) return;

					// 检查文件大小（限制为 5MB）
					if (file.size > 5 * 1024 * 1024) {
						alert('照片大小不能超过 5MB');
						return;
					}

					const reader = new FileReader();
					reader.onload = function(e) {
						currentRecordPhoto = e.target.result;

						// 显示预览
						const preview = document.getElementById('photoPreview');
						preview.innerHTML = `<img src="${currentRecordPhoto}" alt="照片预览">`;

						// 显示移除按钮
						document.getElementById('removePhotoBtn').style.display = 'block';
					};
					reader.readAsDataURL(file);
				}

				// 👇👇👇 添加移除照片函数
				function removeRecordPhoto(event) {
					event.stopPropagation();

					currentRecordPhoto = null;
					document.getElementById('recordPhotoInput').value = '';
					document.getElementById('photoPreview').innerHTML = `
					<div class="upload-placeholder">
						<span style="font-size: 48px;">📸</span>
						<p>点击上传植物照片</p>
						<p style="font-size: 12px; color: #999;">支持 JPG、PNG 格式</p>
					</div>
				`;
					document.getElementById('removePhotoBtn').style.display = 'none';
				}

				function displayGrowthRecords() {
					const container = document.getElementById('growthRecords');

					if (growthRecords.length === 0) {
						container.innerHTML = `
						<div style="text-align: center; padding: 40px; color: #66bb6a;">
							<div style="font-size: 60px; margin-bottom: 15px;">📖</div>
							<p>暂无生长记录，点击上方按钮添加第一条记录吧！</p>
						</div>
					`;
						return;
					}

					container.innerHTML = '';

					// 按日期倒序排列
					const sortedRecords = [...growthRecords].sort((a, b) => new Date(b.date) - new Date(a.date));

					sortedRecords.forEach((record, index) => {
						const recordDiv = document.createElement('div');
						recordDiv.className = 'growth-record-item';

						const header = document.createElement('div');
						header.className = 'record-header';

						const date = document.createElement('div');
						date.className = 'record-date';
						date.textContent = `📅 ${record.date}`;

						const actions = document.createElement('div');
						actions.className = 'record-actions';

						const deleteBtn = document.createElement('button');
						deleteBtn.textContent = '🗑️';
						deleteBtn.title = '删除记录';
						deleteBtn.onclick = () => deleteGrowthRecord(record.id);

						actions.appendChild(deleteBtn);
						header.appendChild(date);
						header.appendChild(actions);

						const content = document.createElement('div');
						content.className = 'record-content';
						content.textContent = record.content;

						recordDiv.appendChild(header);
						recordDiv.appendChild(content);

						// 👇👇👇 如果有照片，显示照片
						if (record.photo) {
							const photoDiv = document.createElement('div');
							photoDiv.className = 'record-photo';
							photoDiv.innerHTML =
								`<img src="${record.photo}" alt="植物照片" onclick="viewPhoto('${record.photo}')">`;
							recordDiv.appendChild(photoDiv);
						}

						container.appendChild(recordDiv);
					});
				}


				function saveGrowthRecord() {
					const date = document.getElementById('recordDate').value;
					const content = document.getElementById('recordContent').value.trim();

					if (!date || !content) {
						alert('请填写所有字段');
						return;
					}

					const record = {
						id: Date.now(),
						date: date,
						content: content,
						photo: currentRecordPhoto || null // 👈 添加照片数据
					};

					growthRecords.push(record);
					localStorage.setItem('growthRecords', JSON.stringify(growthRecords));

					displayGrowthRecords();
					closeModal('addRecordModal');

					// 清空表单
					document.getElementById('recordDate').value = '';
					document.getElementById('recordContent').value = '';
					// 👇👇👇 清空照片
					if (currentRecordPhoto) {
						removeRecordPhoto(new Event('click'));
					}
				}

				// 👇👇👇 添加查看照片函数
				function viewPhoto(photoData) {
					document.getElementById('photoViewerImage').src = photoData;
					document.getElementById('photoViewerModal').classList.add('active');
				}

				// 👇👇👇 添加关闭照片查看器函数
				function closePhotoViewer() {
					document.getElementById('photoViewerModal').classList.remove('active');
				}

				function deleteGrowthRecord(id) {
					if (!confirm('确定要删除这条记录吗？')) {
						return;
					}

					growthRecords = growthRecords.filter(record => record.id !== id);
					localStorage.setItem('growthRecords', JSON.stringify(growthRecords));
					displayGrowthRecords();
				}

				document.getElementById('addRecordBtn').addEventListener('click', function() {
					document.getElementById('addRecordModal').classList.add('active');
					document.getElementById('recordDate').valueAsDate = new Date();
				});

				// ==================== AI 助手聊天功能 ====================
				const chatMessages = document.getElementById('chatMessages');
				const chatInput = document.getElementById('chatInput');
				const chatSendBtn = document.getElementById('chatSendBtn');
				const conversationHistory = [];

				function addChatMessage(role, content) {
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

				function sendChatMessage() {
					const userMessage = chatInput.value.trim();
					if (!userMessage) return;

					addChatMessage('user', userMessage);
					chatInput.value = '';
					chatSendBtn.disabled = true;
					chatInput.disabled = true;

					conversationHistory.push({
						role: 'user',
						content: userMessage
					});

					// 构建上下文，包含设备数据
					let contextInfo = '';
					if (latestDeviceData && latestDeviceData.length > 0) {
						contextInfo = '\n\n当前设备监测数据：\n';
						latestDeviceData.forEach(item => {
							let value = item.value;
							let unit = '';

							switch (item.identifier) {
								case 'Carbon':
									unit = ' ppm';
									break;
								case 'humi':
									unit = ' %RH';
									break;
								case 'hyetal':
									unit = ' mm';
									break;
								case 'light_intensity':
									unit = ' lux';
									break;
								case 'temp':
									unit = ' °C';
									break;
								case 'turbidity':
									unit = ' NTU';
									break;
								case 'close':
									value = value === '1' ? '开启' : '关闭';
									break;
								case 'pump':
									value = value === '1' ? '开启' : '关闭';
									break;
								case 'rain':
									value = value === '1' ? '有雨' : '无雨';
									break;
							}

							contextInfo += `${item.name}: ${value}${unit}\n`;
						});
					}

					const messages = [{
							role: 'system',
							content: `你是一个专业的植物养护 AI 助手。你可以回答关于植物养护、病虫害防治、浇水施肥、光照温度等各方面的问题。请提供专业、实用的建议，语言要通俗易懂。如果用户询问当前植物状态，请结合提供的设备监测数据进行分析。回答尽量简洁，一般控制在200字以内。${contextInfo}`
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

							// 保持对话历史在合理长度
							if (conversationHistory.length > 20) {
								conversationHistory.splice(0, 2);
							}

							chatSendBtn.disabled = false;
							chatInput.disabled = false;
							chatInput.focus();
						},
						(error) => {
							removeTypingIndicator();
							addChatMessage('system', `抱歉，发生了错误：${error.message}`);
							chatSendBtn.disabled = false;
							chatInput.disabled = false;
							chatInput.focus();
						}
					);
				}

				chatSendBtn.addEventListener('click', sendChatMessage);

				chatInput.addEventListener('keypress', function(e) {
					if (e.key === 'Enter' && !e.shiftKey) {
						e.preventDefault();
						sendChatMessage();
					}
				});

				// ==================== 实时时间显示 ====================
				function updateTime() {
					const now = new Date();

					// 格式化时间
					const hours = String(now.getHours()).padStart(2, '0');
					const minutes = String(now.getMinutes()).padStart(2, '0');
					const seconds = String(now.getSeconds()).padStart(2, '0');
					const timeString = `${hours}:${minutes}:${seconds}`;

					// 格式化日期
					const year = now.getFullYear();
					const month = String(now.getMonth() + 1).padStart(2, '0');
					const day = String(now.getDate()).padStart(2, '0');
					const weekdays = ['星期日', '星期一', '星期二', '星期三', '星期四', '星期五', '星期六'];
					const weekday = weekdays[now.getDay()];
					const dateString = `${year}年${month}月${day}日 ${weekday}`;

					// 更新显示
					const timeElement = document.getElementById('currentTime');
					const dateElement = document.getElementById('currentDate');

					if (timeElement) {
						timeElement.textContent = timeString;
					}

					if (dateElement) {
						dateElement.textContent = dateString;
					}
				}

				// 初始化时间显示
				updateTime();

				// 每秒更新一次
				setInterval(updateTime, 1000);

				// ==================== 植物管理功能 ====================

				// 显示植物列表
				function displayMyPlants() {
					const container = document.getElementById('myPlantsList');
					const countElement = document.getElementById('plantCount');

					if (!container) return;

					// 更新数量
					if (countElement) {
						countElement.textContent = `共 ${myPlants.length} 株`;
					}

					if (myPlants.length === 0) {
						container.innerHTML = `
            <div class="empty-plants">
                <div class="empty-plants-icon">🌱</div>
                <p>还没有添加植物哦，点击上方"添加植物"开始记录吧！</p>
            </div>
        `;
						return;
					}

					container.innerHTML = '';

					myPlants.forEach(plant => {
						const card = document.createElement('div');
						card.className = 'plant-card';
						card.onclick = () => showPlantDetail(plant);

						card.innerHTML = `
            <div class="plant-card-icon">🌿</div>
            <div class="plant-card-name">${plant.name}</div>
            <div class="plant-card-type">${plant.type}</div>
            <div class="plant-card-time">${plant.addTime}</div>
            ${plant.hasEncyclopedia ? '<div class="plant-card-badge">📚 已生成</div>' : ''}
        `;

						container.appendChild(card);
					});
				}

				// 显示植物详情（点击卡片时）
				function showPlantDetail(plant) {
					currentSelectedPlant = plant;

					// 如果还没有生成百科，先弹出确认窗口
					if (!plant.hasEncyclopedia) {
						document.getElementById('selectedPlantName').textContent = plant.name;
						document.getElementById('plantEncyclopediaModal').classList.add('active');
					} else {
						// 如果已有百科，直接显示详情
						showPlantDetailModal(plant);
					}
				}

				// 确认生成百科
				async function confirmGenerateEncyclopedia() {
					const shouldGenerate = document.getElementById('generateEncyclopedia').checked;

					closeModal('plantEncyclopediaModal');

					if (shouldGenerate) {
						// 显示详情弹窗并开始生成
						showPlantDetailModal(currentSelectedPlant, true);
						await generatePlantEncyclopedia(currentSelectedPlant);
					} else {
						// 不生成百科，直接显示详情
						showPlantDetailModal(currentSelectedPlant, false);
					}
				}

				// 显示植物详情弹窗
				function showPlantDetailModal(plant, isGenerating = false) {
					document.getElementById('plantDetailName').textContent = `🌿 ${plant.name}`;
					document.getElementById('detailPlantName').textContent = plant.name;
					document.getElementById('detailPlantType').textContent = plant.type;
					document.getElementById('detailAddTime').textContent = plant.addTime;

					const encyclopediaSection = document.getElementById('encyclopediaSection');
					const encyclopediaContent = document.getElementById('encyclopediaContent');

					if (plant.hasEncyclopedia || isGenerating) {
						encyclopediaSection.style.display = 'block';

						if (isGenerating) {
							encyclopediaContent.innerHTML = '🤖 AI 正在生成百科介绍，请稍候...';
						} else {
							encyclopediaContent.innerHTML = plant.encyclopedia;
						}
					} else {
						encyclopediaSection.style.display = 'none';
					}

					document.getElementById('plantDetailModal').classList.add('active');
				}

				// 生成植物百科（调用 AI）
				async function generatePlantEncyclopedia(plant) {
					const encyclopediaContent = document.getElementById('encyclopediaContent');

					try {
						const prompt = `请用100字左右简要介绍植物"${plant.name}"，包括其特点、生长习性和养护要点。要求语言简洁、通俗易懂。`;

						encyclopediaContent.innerHTML = '🤖 AI 正在思考中...';

						let fullResponse = '';

						const messages = [{
								role: 'system',
								content: '你是一个专业的植物百科助手。'
							},
							{
								role: 'user',
								content: prompt
							}
						];

						await new Promise((resolve, reject) => {
							spark.chat(
								messages,
								(chunk) => {
									fullResponse += chunk;
									encyclopediaContent.innerHTML = fullResponse;
								},
								(fullText, usage) => {
									// 更新植物信息
									plant.encyclopedia = fullText;
									plant.hasEncyclopedia = true;

									// 保存到 localStorage
									const plantIndex = myPlants.findIndex(p => p.id === plant.id);
									if (plantIndex !== -1) {
										myPlants[plantIndex] = plant;
										localStorage.setItem('myPlants', JSON.stringify(myPlants));
									}

									// 刷新列表
									displayMyPlants();
									resolve();
								},
								(error) => {
									encyclopediaContent.innerHTML = '❌ 生成失败，请稍后重试';
									reject(error);
								}
							);
						});

					} catch (error) {
						console.error('生成百科失败:', error);
						encyclopediaContent.innerHTML = '❌ 生成失败，请稍后重试';
					}
				}

				// 删除植物
				function deletePlant() {
					if (!currentSelectedPlant) return;

					if (!confirm(`确定要删除植物"${currentSelectedPlant.name}"吗？`)) {
						return;
					}

					// 从列表中删除
					myPlants = myPlants.filter(p => p.id !== currentSelectedPlant.id);
					localStorage.setItem('myPlants', JSON.stringify(myPlants));

					// 关闭弹窗
					closeModal('plantDetailModal');

					// 刷新列表
					displayMyPlants();

					// 清空当前选中
					currentSelectedPlant = null;

					alert('✅ 植物已删除');
				}


				// ==================== 页面加载时初始化 ====================
				window.addEventListener('load', function() {
					// 显示生长记录
					displayGrowthRecords();

					// 显示植物列表  👈 添加这一行
					displayMyPlants();

					// 自动获取设备数据
					fetchDeviceData();

					// 设置定时刷新（每5分钟）
					setInterval(fetchDeviceData, 5 * 60 * 1000);
				});
			</script>
	</body>
</html>