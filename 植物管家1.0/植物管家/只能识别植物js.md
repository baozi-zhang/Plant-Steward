const express = require('express');
const axios = require('axios');
const cors = require('cors');
const multer = require('multer');
const fs = require('fs');
const puppeteer = require('puppeteer');

const app = express();
const upload = multer({ dest: 'uploads/' });

// 允许跨域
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
        
        // 设置视口大小
        await page.setViewport({ width: 1280, height: 720 });
        
        console.log('🌐 正在访问:', url);
        
        // 访问页面,增加超时时间
        await page.goto(url, { 
            waitUntil: 'networkidle0',
            timeout: 60000 
        });
        
        // 等待页面完全加载 (修复后的写法)
        console.log('⏳ 等待页面加载...');
        await new Promise(resolve => setTimeout(resolve, 3000));  // ✅ 修复
        
        console.log('📸 正在截图...');
        const screenshot = await page.screenshot({ 
            type: 'jpeg',
            quality: 80,
            fullPage: false
        });
        
        await browser.close();
        console.log('✅ 截图完成!');
        
        // 转为base64
        return screenshot.toString('base64');
        
    } catch (error) {
        if (browser) {
            await browser.close();
        }
        console.error('❌ 截图失败:', error.message);
        throw new Error(`截图失败: ${error.message}`);
    }
}

// 植物识别接口
app.post('/api/recognize-plant', upload.single('image'), async (req, res) => {
    try {
        let imageBase64;
        
        console.log('📥 收到识别请求');
        
        // 方式1: 用户上传图片文件
        if (req.file) {
            console.log('📁 处理上传的文件');
            const imageBuffer = fs.readFileSync(req.file.path);
            imageBase64 = imageBuffer.toString('base64');
            fs.unlinkSync(req.file.path);
        } 
        // 方式2: 前端直接传base64图片
        else if (req.body.image) {
            console.log('🖼️ 处理base64图片');
            imageBase64 = req.body.image;
        }
        // 方式3: 传入监控URL,后端截图 ⭐⭐⭐
        else if (req.body.url) {
            console.log('🌐 收到监控URL:', req.body.url);
            
            // 验证URL格式
            try {
                new URL(req.body.url);
            } catch (e) {
                return res.status(400).json({ error: 'URL格式不正确' });
            }
            
            // 使用Puppeteer截图
            imageBase64 = await captureWebpage(req.body.url);
        } 
        else {
            return res.status(400).json({ error: '缺少图片、base64或URL' });
        }

        // 获取百度 access_token
        console.log('🔑 获取百度API token...');
        const accessToken = await getAccessToken();

        console.log('🤖 调用百度植物识别API...');
        
        // 调用百度植物识别 API
        const response = await axios.post(
            `https://aip.baidubce.com/rest/2.0/image-classify/v1/plant?access_token=${accessToken}`,
            `image=${encodeURIComponent(imageBase64)}`,
            {
                headers: {
                    'Content-Type': 'application/x-www-form-urlencoded'
                }
            }
        );

        console.log('✅ 识别成功!');
        res.json(response.data);

    } catch (error) {
        console.error('❌ 识别失败:', error.message);
        res.status(500).json({ 
            error: '识别失败', 
            details: error.message 
        });
    }
});

// 启动服务器
const PORT = 3000;
app.listen(PORT, () => {
    console.log(`🚀 后端服务器运行在 http://localhost:${PORT}`);
    console.log(`📡 支持的识别方式:`);
    console.log(`   1. 上传图片文件`);
    console.log(`   2. 传入base64图片`);
    console.log(`   3. 传入监控URL自动截图`);
});