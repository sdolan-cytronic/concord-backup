const __vite__mapDeps=(i,m=__vite__mapDeps,d=(m.f||(m.f=["assets/motion-vG83vaJu.js","assets/react-Bajhj5dR.js","assets/FeatureFlagsContext-CTsChN9v.js","assets/RyuBreak-BT2UuBal.js","assets/react-dom-CE97r3rq.js","assets/jsx-runtime-QgZyJbn2.js","assets/motion-tl8nT32H.js","assets/emotion-is-prop-valid.esm-C42dJWWm.js","assets/sendMessage-CEp4NUjS.js"])))=>i.map(i=>d[i]);
import{s as e,t}from"./react-Bajhj5dR.js";import"./modulepreload-polyfill-BxR_cmXS.js";import{$n as n,K as r,M as i,Qn as a,Zn as o,kt as s,t as c}from"./RyuBreak-BT2UuBal.js";import{t as l}from"./DeveloperToolsInspector-BhvbogME.js";import{t as u}from"./jsx-runtime-QgZyJbn2.js";import{i as d,t as f}from"./RyuProvider-B-AKwkiG.js";import{t as p,v as m,z as h}from"./segmentTrack-pNMeys8c.js";import"./react-dom-CE97r3rq.js";import{t as g}from"./client-SziltE43.js";var _=g(),v=e(t(),1),y=u(),b=[{text:`grab a coffee`,emoji:`☕`,color:`mist`},{text:`send that email`,emoji:`✉️`,color:`spring`},{text:`catch up on Slack`,emoji:`💬`,color:`magnolia`},{text:`have a snack`,emoji:`🥨`,color:`blaze`}],x=3e3,S=`active`;function C(){let e=E(b.length,x),t=D(e),n=(0,v.useRef)(null),a=(0,v.useRef)([]),o=(0,v.useRef)(null),s=t!==void 0&&t!==e,l=new URLSearchParams(window.location.search).has(S);w({enabled:l});let u=(0,v.useCallback)(()=>{let t=a.current[e],r=n.current;!t||!r||(r.style.width=`${t.offsetWidth}px`)},[e]);(0,v.useLayoutEffect)(()=>{u()},[u]),(0,v.useEffect)(()=>{o.current?.disconnect();let t=a.current[e];if(t){let e=new ResizeObserver(()=>{u()});e.observe(t),o.current=e}let n=!0;return document.fonts.ready.then(()=>{n&&u()}),()=>{n=!1,o.current?.disconnect(),o.current=null}},[e,u]);function d(){l&&p(`Ralph Hidden Window Minimize Button Clicked`),chrome.windows.getCurrent(e=>{e.id&&chrome.windows.update(e.id,{state:`minimized`})})}return(0,y.jsxs)(O,{children:[(0,y.jsx)(k,{}),(0,y.jsx)(z,{}),(0,y.jsxs)(h,{direction:`column`,children:[(0,y.jsx)(j,{type:`ramp`,size:`xl`}),(0,y.jsx)(c,{size:`l`}),(0,y.jsxs)(M,{children:[(0,y.jsxs)(A,{size:`xl`,align:`center`,children:[`Ramp is grabbing your receipts, so you can`,` `,(0,y.jsxs)(L,{ref:n,$animate:s,children:[`​`,b.map((n,r)=>(0,y.jsxs)(R,{ref:e=>{a.current[r]=e},$state:T({index:r,activeIndex:e,previousActiveIndex:t,shouldAnimate:s}),children:[(0,y.jsx)(N,{$color:n.color,children:n.text}),` `,n.emoji]},n.color))]})]}),(0,y.jsxs)(i.p,{color:`hushed`,size:`l`,align:`center`,children:[(0,y.jsx)(r,{size:`l`,onClick:d,children:`Minimize this window`}),`, we’ll close it for you after we find your receipts.`]})]})]})]})}function w({enabled:e}){let t=(0,v.useRef)(!1),n=(0,v.useRef)(null),r=(0,v.useRef)(void 0);(0,v.useEffect)(()=>{if(!e)return;chrome.windows.getCurrent(e=>{n.current=e.id??null,r.current=e.state});let i=()=>{a()};return window.addEventListener(`focus`,i),()=>{window.removeEventListener(`focus`,i)};async function a(){let e=n.current;if(e===null)return;let i=await chrome.windows.get(e);if(t.current)return;let a=r.current===`minimized`&&i.state!==void 0&&i.state!==`minimized`;r.current=i.state,a&&(t.current=!0,p(`Ralph Hidden Window Seen`))}},[e])}function T({index:e,activeIndex:t,previousActiveIndex:n,shouldAnimate:r}){return r?e===t?`enter`:e===n?`exit`:`hidden`:e===t?`visible`:`hidden`}function E(e,t){let[n,r]=(0,v.useState)(0);return(0,v.useEffect)(()=>{let n=setInterval(()=>{r(t=>(t+1)%e)},t);return()=>clearInterval(n)},[e,t]),n}function D(e){let[t,n]=(0,v.useState)(void 0),[r,i]=(0,v.useState)(e);return r!==e&&(n(r),i(e)),t}var O=o.div`
  background: ${({theme:e})=>e.ryuColors.emptyShade};
  min-height: 100vh;
  display: flex;
  justify-content: center;
  padding-top: 25vh;
`,k=o.div`
  position: absolute;
  inset: 0;
  opacity: 0.8;
  background: radial-gradient(
    75% 75% at 100% 100%,
    rgba(228, 242, 34, 0.25) 0%,
    rgba(255, 255, 255, 0) 100%
  );
  pointer-events: none;
`,A=o(i.h)`
  line-height: 64px !important;
`,j=o(s)`
  height: 74px;
  width: 74px;
`,M=o.div`
  max-width: 900px;
`,N=o.span`
  color: ${({theme:e,$color:t})=>e.ryuBrandColors.foreground[t]};
`,P=n`
  0% {
    transform: translateY(50%);
    opacity: 0;
  }
  40% {
    opacity: 1;
  }
  100% {
    transform: translateY(0);
    opacity: 1;
  }
`,F=n`
  0% {
    transform: translateY(0);
    opacity: 1;
  }
  40% {
    opacity: 0;
  }
  100% {
    transform: translateY(-50%);
    opacity: 0;
  }
`,I=`0.5s`,L=o.span`
  display: inline-block;
  position: relative;
  vertical-align: baseline;
  transition: ${({$animate:e})=>e?`width ${I} ease`:`none`};
`,R=o.span`
  position: absolute;
  left: 0;
  top: 0;
  white-space: nowrap;
  ${({$state:e})=>e===`visible`?a`
        opacity: 1;
        transform: translateY(0);
        animation: none;
      `:e===`hidden`?a`
        opacity: 0;
        transform: translateY(0);
        animation: none;
      `:e===`enter`?a`
        animation: ${P} ${I} ease forwards;
      `:a`
      animation: ${F} ${I} ease forwards;
    `}
`;function z(){return(0,y.jsx)(B,{children:(0,y.jsxs)(h,{direction:`column`,gapSize:`s`,children:[(0,y.jsx)(`svg`,{width:`131`,height:`101`,viewBox:`0 0 131 101`,fill:`none`,children:(0,y.jsx)(`path`,{d:`M1 99.5843C1 95.4039 1.4567 86.6941 3.42286 81.7148C6.79063 73.186 12.4479 68.3597 20.7695 62.7452C29.26 57.0167 45.3873 53.6997 45.3873 53.6997C45.3873 53.6997 59.855 52.0027 65.582 45.7559C69.1674 41.8452 72.8289 38.1623 71.6606 33.6061C70.3316 28.4227 64.3021 27.6504 58.9993 28.3675C55.0234 28.9051 52.2579 31.0054 50.0882 33.4799C47.9614 35.9053 46.8352 41.6181 49.277 45.7559C51.1437 48.9192 53.7442 49.4709 57.082 51.0039C64.0898 54.2226 76.7552 52.7083 76.7552 52.7083C76.7552 52.7083 84.5959 51.0036 89.2291 48.8835C96.7705 45.4327 100.374 42.0218 106.207 36.1261C110.949 31.3322 113.922 27.3002 116.81 22.4972C122.929 12.3206 123.844 3.72519 124.292 1.14648C124.434 0.325751 120.182 3.08801 116.157 6.08612C114.955 6.98216 115.359 6.47487 116.2 5.79255C118.218 4.15463 120.301 3.1784 121.742 2.98817C122.434 2.89687 123.066 3.03421 123.707 3.66423C124.987 5.46849 126.284 7.5941 127.494 9.23813C128.064 9.96639 128.547 10.4794 129.737 11.3106`,stroke:`#B9B4B1`,strokeWidth:`2`,strokeLinecap:`round`})}),(0,y.jsx)(i.p,{color:`hushed`,size:`s`,font:`monospace`,children:`Noticed tabs? We're looking for your receipts here.`})]})})}var B=o.div`
  position: absolute;
  top: 24px;
  left: 10%;
  width: 300px;
  pointer-events: none;
`,V=document.getElementById(`root`);if(!V)throw Error(`Could not find root element`);d({appRootElement:V}),(0,_.createRoot)(V).render((0,y.jsx)(v.StrictMode,{children:(0,y.jsxs)(f,{motionConfig:{features:()=>m(async()=>{let{ryuMotionFeatures:e}=await import(`./motion-vG83vaJu.js`);return{ryuMotionFeatures:e}},__vite__mapDeps([0,1,2,3,4,5,6,7,8])).then(({ryuMotionFeatures:e})=>e)},theme:`ryu-light`,children:[(0,y.jsx)(l,{}),(0,y.jsx)(C,{})]})}));