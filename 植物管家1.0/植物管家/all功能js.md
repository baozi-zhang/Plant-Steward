
//注意事项：要在backend文件夹当中开启后端，以及开启云服务器frq。
const express = require('express');
const axios = require('axios');
const cors = require('cors');
const puppeteer = require('puppeteer');

const app = express();

app.use(cors());
app.use(express.json({ limit: '50mb' }));
app.use(express.urlencoded({ limit: '50mb', extended: true }));

// 百度 AI 配置
const API_KEY = 'O6Xo0L4vj3AvfO4gPW1A9FPx';
const SECRET_KEY = 'dtestxUd9nwB99I6xk6mlrF9XIxrmNdp';

// 获取 access_token
async function getAccessToken() {
    try {
        const response = await axios.get(
            'https://aip.baidubce.com/oauth/2.0/token',
            {
                params: {
                    grant_type: 'client_credentials',
                    client_id: API_KEY,
                    client_secret: SECRET_KEY
                }
            }
        );
        return response.data.access_token;
    } catch (error) {
        throw new Error('获取 token 失败');
    }
}

// 使用Puppeteer截取网页
async function captureWebpage(url) {
    let browser;
    try {
        console.log('🚀 正在启动浏览器...');
        browser = await puppeteer.launch({
            headless: true,
            args: [
                '--no-sandbox',
                '--disable-setuid-sandbox',
                '--disable-web-security',
                '--disable-features=IsolateOrigins,site-per-process'
            ]
        });
        
        const page = await browser.newPage();
        await page.setViewport({ width: 1280, height: 720 });
        
        console.log('🌐 正在访问:', url);
        await page.goto(url, { 
            waitUntil: 'networkidle0',
            timeout: 60000 
        });
        
        console.log('⏳ 等待页面加载...');
        await new Promise(resolve => setTimeout(resolve, 3000));
        
        console.log('📸 正在截图...');
        const screenshot = await page.screenshot({ 
            type: 'jpeg',
            quality: 80,
            fullPage: false
        });
        
        await browser.close();
        console.log('✅ 截图完成!');
        
        return screenshot.toString('base64');
        
    } catch (error) {
        if (browser) {
            await browser.close();
        }
        console.error('❌ 截图失败:', error.message);
        throw new Error(`截图失败: ${error.message}`);
    }
}

// 看图识万物 API（流式返回）
app.post('/api/recognize-anything', async (req, res) => {
    try {
        const { url, question, image } = req.body;
        
        let imageBase64;
        
        // 如果传入URL，先截图
        if (url) {
            console.log('🌐 收到监控URL:', url);
            imageBase64 = await captureWebpage(url);
        } else if (image) {
            imageBase64 = image;
        } else {
            return res.status(400).json({ error: '缺少图片或URL' });
        }

        console.log('🔑 获取百度API token...');
        const accessToken = await getAccessToken();

        console.log('🤖 调用百度看图识万物API...');
        
        // 调用百度看图识万物 API（流式）
        const response = await axios.post(
            `https://aip.baidubce.com/stream/2.0/image-classify/v1/object_recognition?access_token=${accessToken}`,
            {
                image: imageBase64,
                question: question || '这张图片里是什么？',
                search_mode: 'auto',
                search_result: true,
                baike_result: true
            },
            {
                headers: {
                    'Content-Type': 'application/json'
                },
                responseType: 'stream'
            }
        );

        // 设置响应头为流式传输
        res.setHeader('Content-Type', 'text/event-stream');
        res.setHeader('Cache-Control', 'no-cache');
        res.setHeader('Connection', 'keep-alive');

        // 将百度API的流式响应转发给前端
        response.data.pipe(res);

    } catch (error) {
        console.error('❌ 识别失败:', error.message);
        res.status(500).json({ 
            error: '识别失败', 
            details: error.message 
        });
    }
});

// 百度 ERNIE 文字对话（无图模式）
app.post('/api/text-chat', async (req, res) => {
    try {
        const { messages } = req.body;
        if (!messages || messages.length === 0) {
            return res.status(400).json({ error: '缺少消息内容' });
        }

        console.log('🔑 获取百度API token（文字对话）...');
        const accessToken = await getAccessToken();

        console.log('💬 调用百度ERNIE文字对话API...');
        const response = await axios.post(
            `https://aip.baidubce.com/rpc/2.0/ai_custom/v1/wenxinworkshop/chat/ernie-3.5-8k?access_token=${accessToken}`,
            {
                messages: messages,
                stream: true,
                system: '你是一个专业的植物养护AI助手，可以帮助用户分析植物状态、提供养护建议、识别植物种类等。请用简洁专业的中文回答。'
            },
            {
                headers: { 'Content-Type': 'application/json' },
                responseType: 'stream'
            }
        );

        res.setHeader('Content-Type', 'text/event-stream');
        res.setHeader('Cache-Control', 'no-cache');
        res.setHeader('Connection', 'keep-alive');

        response.data.pipe(res);

    } catch (error) {
        console.error('❌ 文字对话失败:', error.message);
        res.status(500).json({
            error: '文字对话失败',
            details: error.message
        });
    }
});

const PORT = 3000;
app.listen(PORT, () => {
    console.log(`🚀 后端服务器运行在 http://localhost:${PORT}`);
    console.log(`📡 支持百度"看图识万物"API + ERNIE文字对话API`);
});
```
