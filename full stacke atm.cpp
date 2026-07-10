<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>SatyamBank ATM System</title>
  <link rel="preconnect" href="https://fonts.googleapis.com">
  <link href="https://fonts.googleapis.com/css2?family=Space+Mono:wght@400;700&family=Syne:wght@400;600;800&display=swap" rel="stylesheet">
  <style>
    :root {
      --bg: #4242db;
      --surface: #111118;
      --card: #16161f;
      --border: #2a2a3a;
      --accent: #00e5a0;
      --accent2: #7b5ea7;
      --danger: #ff4d6d;
      --warn: #ffd166;
      --text: #e8e8f0;
      --muted: #6b6b8a;
      --mono: 'Space Mono', monospace;
      --sans: 'Syne', sans-serif;
    }

    * { box-sizing: border-box; margin: 0; padding: 0; }

    body {
      background: var(--bg);
      color: var(--text);
      font-family: var(--sans);
      min-height: 100vh;
      display: flex;
      flex-direction: column;
    }

    /* -- TOPBAR -- */
    .topbar {
      display: flex;
      align-items: center;
      justify-content: space-between;
      padding: 18px 32px;
      border-bottom: 1px solid var(--border);
      background: var(--surface);
      position: sticky; top: 0; z-index: 100;
    }
    .logo { font-family: var(--mono); font-size: 20px; color: var(--accent); letter-spacing: 2px; }
    .logo span { color: var(--muted); }
    .topbar-right { display: flex; gap: 12px; align-items: center; }
    #userBadge { font-family: var(--mono); font-size: 12px; color: var(--accent); display: none; }
    .dot { width: 8px; height: 8px; border-radius: 50%; background: var(--accent); animation: pulse 2s infinite; display: none; }
    @keyframes pulse { 0%,100%{opacity:1;} 50%{opacity:.3;} }

    /* -- LAYOUT -- */
    .shell {
      display: flex;
      flex: 1;
      min-height: calc(100vh - 61px);
    }

    /* -- SIDEBAR -- */
    .sidebar {
      width: 220px;
      background: var(--surface);
      border-right: 1px solid var(--border);
      padding: 24px 0;
      display: flex;
      flex-direction: column;
      gap: 4px;
      transition: width .3s;
    }
    .sidebar-label {
      font-size: 10px;
      color: var(--muted);
      letter-spacing: 2px;
      padding: 8px 24px 4px;
      text-transform: uppercase;
    }
    .nav-item {
      display: flex;
      align-items: center;
      gap: 12px;
      padding: 12px 24px;
      cursor: pointer;
      color: var(--muted);
      font-size: 14px;
      font-weight: 600;
      border-left: 3px solid transparent;
      transition: all .2s;
      user-select: none;
    }
    .nav-item:hover { color: var(--text); background: rgba(255,255,255,.03); }
    .nav-item.active { color: var(--accent); border-left-color: var(--accent); background: rgba(0,229,160,.06); }
    .nav-item .icon { font-size: 18px; width: 22px; text-align: center; }
    .nav-locked { opacity: .3; pointer-events: none; }

    /* -- MAIN -- */
    .main {
      flex: 1;
      padding: 32px;
      overflow-y: auto;
      background: var(--bg);
    }

    .page { display: none; animation: fadeIn .3s ease; }
    .page.active { display: block; }
    @keyframes fadeIn { from{opacity:0;transform:translateY(8px);} to{opacity:1;transform:translateY(0);} }

    /* -- PAGE HEADERS -- */
    .page-header { margin-bottom: 28px; }
    .page-header h2 {
      font-size: 28px;
      font-weight: 800;
      color: var(--text);
      letter-spacing: -1px;
    }
    .page-header p { color: var(--muted); font-size: 14px; margin-top: 4px; font-family: var(--mono); }

    /* -- CARDS -- */
    .card {
      background: var(--card);
      border: 1px solid var(--border);
      border-radius: 16px;
      padding: 24px;
      margin-bottom: 20px;
    }
    .card h3 { font-size: 14px; color: var(--muted); text-transform: uppercase; letter-spacing: 2px; margin-bottom: 16px; }

    /* -- FORM ELEMENTS -- */
    .form-group { margin-bottom: 16px; }
    .form-group label {
      display: block;
      font-size: 11px;
      color: var(--muted);
      letter-spacing: 2px;
      text-transform: uppercase;
      margin-bottom: 8px;
      font-family: var(--mono);
    }
    input[type=text], input[type=number], input[type=password], input[type=email] {
      width: 100%;
      padding: 13px 16px;
      background: var(--surface);
      border: 1px solid var(--border);
      border-radius: 10px;
      color: var(--text);
      font-family: var(--mono);
      font-size: 14px;
      outline: none;
      transition: border-color .2s;
    }
    input:focus { border-color: var(--accent); }
    input::placeholder { color: var(--muted); }

    /* -- BUTTONS -- */
    .btn {
      padding: 13px 24px;
      border: none;
      border-radius: 10px;
      font-family: var(--sans);
      font-weight: 700;
      font-size: 14px;
      cursor: pointer;
      transition: all .2s;
      letter-spacing: .5px;
    }
    .btn-primary {
      background: var(--accent);
      color: #000;
      width: 100%;
    }
    .btn-primary:hover { filter: brightness(1.1); transform: translateY(-1px); box-shadow: 0 8px 24px rgba(0,229,160,.3); }
    .btn-secondary {
      background: transparent;
      border: 1px solid var(--border);
      color: var(--text);
      width: 100%;
    }
    .btn-secondary:hover { border-color: var(--accent); color: var(--accent); }
    .btn-danger {
      background: transparent;
      border: 1px solid var(--danger);
      color: var(--danger);
      width: 100%;
    }
    .btn-danger:hover { background: var(--danger); color: #fff; }
    .btn-warn {
      background: transparent;
      border: 1px solid var(--warn);
      color: var(--warn);
      width: 100%;
    }
    .btn-warn:hover { background: var(--warn); color: #000; }

    .btn-row { display: grid; grid-template-columns: 1fr 1fr; gap: 12px; margin-top: 8px; }
    .btn-row3 { display: grid; grid-template-columns: 1fr 1fr 1fr; gap: 10px; margin-top: 8px; }

    /* -- TOAST -- */
    #toast {
      position: fixed;
      bottom: 32px;
      right: 32px;
      background: var(--card);
      border: 1px solid var(--border);
      border-radius: 12px;
      padding: 16px 22px;
      font-family: var(--mono);
      font-size: 13px;
      color: var(--text);
      display: none;
      z-index: 999;
      max-width: 320px;
      border-left: 4px solid var(--accent);
      box-shadow: 0 16px 48px rgba(0,0,0,.5);
      animation: slideIn .3s ease;
    }
    @keyframes slideIn { from{transform:translateX(60px);opacity:0;} to{transform:translateX(0);opacity:1;} }
    #toast.error { border-left-color: var(--danger); }
    #toast.warn { border-left-color: var(--warn); }

    /* -- DASHBOARD WIDGETS -- */
    .stats-grid { display: grid; grid-template-columns: repeat(3, 1fr); gap: 16px; margin-bottom: 20px; }
    .stat-card {
      background: var(--card);
      border: 1px solid var(--border);
      border-radius: 16px;
      padding: 20px;
      position: relative;
      overflow: hidden;
    }
    .stat-card::after {
      content: '';
      position: absolute;
      top: -20px; right: -20px;
      width: 80px; height: 80px;
      border-radius: 50%;
      opacity: .08;
    }
    .stat-card.green::after { background: var(--accent); }
    .stat-card.purple::after { background: var(--accent2); }
    .stat-card.red::after { background: var(--danger); }
    .stat-label { font-size: 11px; color: var(--muted); text-transform: uppercase; letter-spacing: 2px; font-family: var(--mono); }
    .stat-value { font-family: var(--mono); font-size: 26px; font-weight: 700; color: var(--text); margin-top: 8px; }
    .stat-value.green { color: var(--accent); }
    .stat-value.purple { color: var(--accent2); }
    .stat-value.red { color: var(--danger); }
    .stat-sub { font-size: 11px; color: var(--muted); margin-top: 6px; font-family: var(--mono); }

    /* -- BALANCE CARD -- */
    .balance-card {
      background: linear-gradient(135deg, #1a1a2e 0%, #16213e 50%, #0f3460 100%);
      border: 1px solid #2a3a5a;
      border-radius: 20px;
      padding: 28px;
      margin-bottom: 20px;
      position: relative;
      overflow: hidden;
    }
    .balance-card::before {
      content: '';
      position: absolute;
      top: -60px; right: -60px;
      width: 200px; height: 200px;
      border-radius: 50%;
      background: radial-gradient(circle, rgba(0,229,160,.15), transparent);
    }
    .balance-card .bc-label { font-family: var(--mono); font-size: 11px; color: rgba(255,255,255,.4); letter-spacing: 3px; text-transform: uppercase; }
    .balance-card .bc-amount { font-family: var(--mono); font-size: 42px; font-weight: 700; color: var(--accent); margin: 10px 0; }
    .balance-card .bc-name { font-size: 16px; font-weight: 600; color: rgba(255,255,255,.7); }
    .balance-card .bc-acc { font-family: var(--mono); font-size: 12px; color: rgba(255,255,255,.35); letter-spacing: 4px; margin-top: 4px; }
    .chip {
      display: inline-block;
      width: 36px; height: 26px;
      background: linear-gradient(135deg, #d4a017, #f5c842);
      border-radius: 5px;
      margin-bottom: 16px;
    }

    /* -- TRANSACTIONS -- */
    .tx-list { display: flex; flex-direction: column; gap: 10px; }
    .tx-item {
      display: flex;
      align-items: center;
      justify-content: space-between;
      padding: 14px 18px;
      background: var(--surface);
      border-radius: 12px;
      border: 1px solid var(--border);
      transition: border-color .2s;
    }
    .tx-item:hover { border-color: var(--accent); }
    .tx-left { display: flex; align-items: center; gap: 14px; }
    .tx-icon {
      width: 38px; height: 38px;
      border-radius: 10px;
      display: flex; align-items: center; justify-content: center;
      font-size: 18px;
    }
    .tx-icon.dep { background: rgba(0,229,160,.12); }
    .tx-icon.wit { background: rgba(255,77,109,.12); }
    .tx-icon.und { background: rgba(255,209,102,.12); }
    .tx-info .tx-type { font-weight: 700; font-size: 14px; color: var(--text); }
    .tx-info .tx-time { font-family: var(--mono); font-size: 11px; color: var(--muted); margin-top: 2px; }
    .tx-amount { font-family: var(--mono); font-weight: 700; font-size: 16px; }
    .tx-amount.dep { color: var(--accent); }
    .tx-amount.wit { color: var(--danger); }
    .tx-badge {
      display: inline-block;
      font-family: var(--mono);
      font-size: 10px;
      padding: 3px 10px;
      border-radius: 20px;
      margin-left: 8px;
    }
    .tx-badge.dep { background: rgba(0,229,160,.1); color: var(--accent); }
    .tx-badge.wit { background: rgba(255,77,109,.1); color: var(--danger); }

    /* -- ACCOUNTS TABLE (admin) -- */
    .table-wrap { overflow-x: auto; }
    table { width: 100%; border-collapse: collapse; }
    th {
      font-family: var(--mono); font-size: 11px;
      color: var(--muted); text-transform: uppercase;
      letter-spacing: 2px; padding: 12px 16px;
      text-align: left; border-bottom: 1px solid var(--border);
    }
    td {
      font-family: var(--mono); font-size: 13px;
      padding: 14px 16px; color: var(--text);
      border-bottom: 1px solid rgba(255,255,255,.04);
    }
    tr:hover td { background: rgba(255,255,255,.02); }
    .badge {
      display: inline-block;
      padding: 3px 10px;
      border-radius: 20px;
      font-size: 11px;
    }
    .badge-green { background: rgba(0,229,160,.1); color: var(--accent); }
    .badge-purple { background: rgba(123,94,167,.15); color: var(--accent2); }

    /* -- QUICK AMOUNT BUTTONS -- */
    .quick-amounts { display: flex; gap: 8px; flex-wrap: wrap; margin-bottom: 12px; }
    .qa-btn {
      padding: 7px 14px;
      background: var(--surface);
      border: 1px solid var(--border);
      border-radius: 8px;
      color: var(--muted);
      font-family: var(--mono);
      font-size: 12px;
      cursor: pointer;
      transition: all .2s;
    }
    .qa-btn:hover { border-color: var(--accent); color: var(--accent); background: rgba(0,229,160,.05); }

    /* -- PIN DOTS -- */
    .pin-display { display: flex; gap: 12px; justify-content: center; margin: 20px 0; }
    .pin-dot {
      width: 16px; height: 16px;
      border-radius: 50%;
      background: var(--border);
      transition: background .2s;
    }
    .pin-dot.filled { background: var(--accent); }

    /* -- KEYPAD -- */
    .keypad {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      gap: 10px;
      max-width: 260px;
      margin: 0 auto;
    }
    .key {
      padding: 18px;
      background: var(--surface);
      border: 1px solid var(--border);
      border-radius: 12px;
      text-align: center;
      font-family: var(--mono);
      font-size: 18px;
      color: var(--text);
      cursor: pointer;
      transition: all .15s;
      user-select: none;
    }
    .key:hover { border-color: var(--accent); color: var(--accent); background: rgba(0,229,160,.05); }
    .key:active { transform: scale(.95); }
    .key.clear { color: var(--danger); border-color: rgba(255,77,109,.3); }
    .key.ok { background: var(--accent); color: #000; font-weight: 700; border-color: var(--accent); }
    .key.ok:hover { filter: brightness(1.1); }

    /* -- TRANSFER -- */
    .transfer-arrow {
      text-align: center; font-size: 28px; color: var(--accent);
      margin: 8px 0;
    }

    /* -- EMPTY STATE -- */
    .empty-state {
      text-align: center; padding: 60px 20px;
      color: var(--muted); font-family: var(--mono);
    }
    .empty-state .es-icon { font-size: 48px; margin-bottom: 16px; }
    .empty-state p { font-size: 13px; }

    /* -- MINI CHART -- */
    .chart-wrap { margin-top: 12px; }
    canvas { width: 100%; }

    /* -- SCROLLBAR -- */
    ::-webkit-scrollbar { width: 6px; }
    ::-webkit-scrollbar-track { background: var(--bg); }
    ::-webkit-scrollbar-thumb { background: var(--border); border-radius: 3px; }

    /* -- DIVIDER -- */
    .divider { border: none; border-top: 1px solid var(--border); margin: 20px 0; }

    /* -- RESPONSIVE -- */
    @media(max-width:700px) {
      .stats-grid { grid-template-columns: 1fr 1fr; }
      .sidebar { width: 60px; }
      .sidebar .nav-item span { display: none; }
      .sidebar-label { display: none; }
      .main { padding: 20px 16px; }
    }
  </style>
</head>
<body>

<!-- TOP BAR -->
<div class="topbar">
  <div class="logo">Satyam<span>BANK</span> <span style="font-size:11px;color:var(--muted);letter-spacing:1px;">ATM</span></div>
  <div class="topbar-right">
    <div class="dot" id="onlineDot"></div>
    <div id="userBadge"></div>
  </div>
</div>

<div class="shell">
  <!-- SIDEBAR -->
  <div class="sidebar" id="sidebar">
    <div class="sidebar-label">Public</div>
    <div class="nav-item active" data-page="createPage" onclick="showPage('createPage',this)">
      <span class="icon">?</span><span>Create Account</span>
    </div>
    <div class="nav-item" data-page="loginPage" onclick="showPage('loginPage',this)">
      <span class="icon">??</span><span>Login</span>
    </div>

    <div class="sidebar-label" style="margin-top:16px;">Banking</div>
    <div class="nav-item nav-locked" id="nav-dashboard" data-page="dashPage" onclick="showPage('dashPage',this)">
      <span class="icon">??</span><span>Dashboard</span>
    </div>
    <div class="nav-item nav-locked" id="nav-transact" data-page="transactPage" onclick="showPage('transactPage',this)">
      <span class="icon">??</span><span>Transact</span>
    </div>
    <div class="nav-item nav-locked" id="nav-transfer" data-page="transferPage" onclick="showPage('transferPage',this)">
      <span class="icon">??</span><span>Transfer</span>
    </div>
    <div class="nav-item nav-locked" id="nav-history" data-page="historyPage" onclick="showPage('historyPage',this)">
      <span class="icon">??</span><span>History</span>
    </div>
    <div class="nav-item nav-locked" id="nav-settings" data-page="settingsPage" onclick="showPage('settingsPage',this)">
      <span class="icon">??</span><span>Settings</span>
    </div>

    <div class="sidebar-label" style="margin-top:16px;">Admin</div>
    <div class="nav-item" data-page="adminPage" onclick="showPage('adminPage',this)">
      <span class="icon">???</span><span>Admin Panel</span>
    </div>

    <div style="flex:1;"></div>
    <div class="nav-item nav-locked" id="nav-logout" onclick="logout()" style="margin-top:8px;">
      <span class="icon">??</span><span>Logout</span>
    </div>
  </div>

  <!-- MAIN CONTENT -->
  <div class="main">

    <CREATE ACCOUNT PAGE>
    <div class="page active" id="createPage">
      <div class="page-header">
        <h2>Open Account</h2>
        <p>  create_new_account</p>
      </div>
      <div class="card" style="max-width:480px;">
        <h3>Account Details</h3>
        <div class="form-group">
          <label>Account Number</label>
          <input type="number" id="accNo" placeholder="e.g. 100001" />
        </div>
        <div class="form-group">
          <label>Full Name</label>
          <input type="text" id="name" placeholder="Your full name" />
        </div>
        <div class="form-group">
          <label>Email</label>
          <input type="email" id="email" placeholder="user@email.com" />
        </div>
        <div class="form-group">
          <label>4-Digit PIN</label>
          <input type="password" id="pin" placeholder="����" maxlength="4" />
        </div>
        <div class="form-group">
          <label>Initial Deposit (?)</label>
          <input type="number" id="initBalance" placeholder="Minimum ?500" />
        </div>
        <div class="form-group">
          <label>Account Type</label>
          <select id="accType" style="width:100%;padding:13px 16px;background:var(--surface);border:1px solid var(--border);border-radius:10px;color:var(--text);font-family:var(--mono);font-size:14px;outline:none;">
            <option value="savings">Savings Account</option>
            <option value="current">Current Account</option>
          </select>
        </div>
        <button class="btn btn-primary" onclick="createAccount()">Create Account ?</button>
      </div>
    </div>

    <!-- -- LOGIN -- -->
    <div class="page" id="loginPage">
      <div class="page-header">
        <h2>Secure Login</h2>
        <p>// authenticate_user</p>
      </div>
      <div class="card" style="max-width:380px;">
        <h3>Enter Credentials</h3>
        <div class="form-group">
          <label>Account Number</label>
          <input type="number" id="loginAccNo" placeholder="Account Number" />
        </div>
        <div class="form-group" style="margin-bottom:20px;">
          <label>PIN</label>
          <div class="pin-display">
            <div class="pin-dot" id="pd0"></div>
            <div class="pin-dot" id="pd1"></div>
            <div class="pin-dot" id="pd2"></div>
            <div class="pin-dot" id="pd3"></div>
          </div>
          <div class="keypad">
            <div class="key" onclick="kp(1)">1</div>
            <div class="key" onclick="kp(2)">2</div>
            <div class="key" onclick="kp(3)">3</div>
            <div class="key" onclick="kp(4)">4</div>
            <div class="key" onclick="kp(5)">5</div>
            <div class="key" onclick="kp(6)">6</div>
            <div class="key" onclick="kp(7)">7</div>
            <div class="key" onclick="kp(8)">8</div>
            <div class="key" onclick="kp(9)">9</div>
            <div class="key clear" onclick="kpClear()">?</div>
            <div class="key" onclick="kp(0)">0</div>
            <div class="key ok" onclick="loginAccount()">OK</div>
          </div>
        </div>
      </div>
    </div>

    <!-- -- DASHBOARD -- -->
    <div class="page" id="dashPage">
      <div class="page-header">
        <h2 id="dashGreet">Dashboard</h2>
        <p id="dashSub">// account_overview</p>
      </div>

      <div class="balance-card">
        <div class="chip"></div>
        <div class="bc-label">Available Balance</div>
        <div class="bc-amount" id="dashBalance">?0.00</div>
        <div class="bc-name" id="dashName">�</div>
        <div class="bc-acc" id="dashAcc">XXXX XXXX</div>
      </div>

      <div class="stats-grid">
        <div class="stat-card green">
          <div class="stat-label">Total Deposited</div>
          <div class="stat-value green" id="statDep">?0</div>
          <div class="stat-sub">All time</div>
        </div>
        <div class="stat-card red">
          <div class="stat-label">Total Withdrawn</div>
          <div class="stat-value red" id="statWit">?0</div>
          <div class="stat-sub">All time</div>
        </div>
        <div class="stat-card purple">
          <div class="stat-label">Transactions</div>
          <div class="stat-value purple" id="statTx">0</div>
          <div class="stat-sub">Total count</div>
        </div>
      </div>

      <div class="card">
        <h3>Recent Transactions</h3>
        <div id="recentTx" class="tx-list"></div>
      </div>
    </div>

    <!-- -- TRANSACT -- -->
    <div class="page" id="transactPage">
      <div class="page-header">
        <h2>Transact</h2>
        <p>// deposit_or_withdraw</p>
      </div>

      <div class="card" style="max-width:440px;">
        <h3>Quick Amount</h3>
        <div class="quick-amounts" id="quickAmounts">
          <div class="qa-btn" onclick="setAmt(500)">?500</div>
          <div class="qa-btn" onclick="setAmt(1000)">?1,000</div>
          <div class="qa-btn" onclick="setAmt(2000)">?2,000</div>
          <div class="qa-btn" onclick="setAmt(5000)">?5,000</div>
          <div class="qa-btn" onclick="setAmt(10000)">?10,000</div>
        </div>
        <div class="form-group">
          <label>Amount (?)</label>
          <input type="number" id="txAmount" placeholder="Or enter custom amount" />
        </div>
        <div class="form-group">
          <label>Note (optional)</label>
          <input type="text" id="txNote" placeholder="e.g. Grocery, Salary..." />
        </div>
        <div class="btn-row">
          <button class="btn btn-secondary" onclick="deposit()" style="border-color:var(--accent);color:var(--accent);">? Deposit</button>
          <button class="btn btn-danger" onclick="withdraw()">? Withdraw</button>
        </div>
        <hr class="divider">
        <button class="btn btn-warn" onclick="undoLast()">? Undo Last Transaction</button>
      </div>
    </div>

    <!-- -- TRANSFER -- -->
    <div class="page" id="transferPage">
      <div class="page-header">
        <h2>Fund Transfer</h2>
        <p>// transfer_between_accounts</p>
      </div>
      <div class="card" style="max-width:440px;">
        <h3>Transfer Details</h3>
        <div class="form-group">
          <label>From Account</label>
          <input type="text" id="fromAcc" readonly />
        </div>
        <div class="transfer-arrow">?</div>
        <div class="form-group">
          <label>To Account Number</label>
          <input type="number" id="toAcc" placeholder="Recipient account number" />
        </div>
        <div class="form-group">
          <label>Amount (?)</label>
          <input type="number" id="trfAmount" placeholder="Amount to transfer" />
        </div>
        <div class="form-group">
          <label>Remark</label>
          <input type="text" id="trfRemark" placeholder="Transfer note" />
        </div>
        <button class="btn btn-primary" onclick="transferFunds()">Transfer Funds ?</button>
      </div>
    </div>

    <!-- -- HISTORY -- -->
    <div class="page" id="historyPage">
      <div class="page-header">
        <h2>Transaction History</h2>
        <p>// all_transactions</p>
      </div>
      <div class="card">
        <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:16px;">
          <h3 style="margin:0;">All Entries</h3>
          <select id="histFilter" onchange="renderHistory()" style="background:var(--surface);border:1px solid var(--border);border-radius:8px;color:var(--text);padding:6px 12px;font-family:var(--mono);font-size:12px;outline:none;">
            <option value="all">All</option>
            <option value="Deposit">Deposits</option>
            <option value="Withdraw">Withdrawals</option>
            <option value="Transfer">Transfers</option>
          </select>
        </div>
        <div id="histList" class="tx-list"></div>
      </div>
    </div>

    <!-- -- SETTINGS -- -->
    <div class="page" id="settingsPage">
      <div class="page-header">
        <h2>Settings</h2>
        <p>// account_management</p>
      </div>
      <div class="card" style="max-width:440px;">
        <h3>Change PIN</h3>
        <div class="form-group">
          <label>Current PIN</label>
          <input type="password" id="oldPin" placeholder="Current 4-digit PIN" maxlength="4" />
        </div>
        <div class="form-group">
          <label>New PIN</label>
          <input type="password" id="newPin" placeholder="New 4-digit PIN" maxlength="4" />
        </div>
        <div class="form-group">
          <label>Confirm New PIN</label>
          <input type="password" id="confPin" placeholder="Repeat new PIN" maxlength="4" />
        </div>
        <button class="btn btn-primary" onclick="changePin()">Update PIN</button>
      </div>
      <div class="card" style="max-width:440px;">
        <h3>Account Info</h3>
        <div id="settingsInfo" style="font-family:var(--mono);font-size:13px;color:var(--muted);line-height:2;"></div>
      </div>
      <div class="card" style="max-width:440px;border-color:rgba(255,77,109,.3);">
        <h3 style="color:var(--danger);">Danger Zone</h3>
        <button class="btn btn-danger" onclick="deleteAccount()">Delete My Account</button>
      </div>
    </div>

    <!-- -- ADMIN -- -->
    <div class="page" id="adminPage">
      <div class="page-header">
        <h2>Admin Panel</h2>
        <p>// all_accounts_overview</p>
      </div>
      <div class="stats-grid" style="grid-template-columns:1fr 1fr 1fr;">
        <div class="stat-card green">
          <div class="stat-label">Total Accounts</div>
          <div class="stat-value green" id="adminTotal">0</div>
        </div>
        <div class="stat-card purple">
          <div class="stat-label">Total Funds</div>
          <div class="stat-value purple" id="adminFunds">?0</div>
        </div>
        <div class="stat-card red">
          <div class="stat-label">Total Transactions</div>
          <div class="stat-value red" id="adminTxCount">0</div>
        </div>
      </div>
      <div class="card">
        <h3>All Accounts</h3>
        <div class="table-wrap">
          <table>
            <thead>
              <tr>
                <th>Account No</th>
                <th>Name</th>
                <th>Type</th>
                <th>Balance</th>
                <th>Transactions</th>
                <th>Status</th>
              </tr>
            </thead>
            <tbody id="adminTable"></tbody>
          </table>
        </div>
      </div>
    </div>

  </div><!-- /main -->
</div><!-- /shell -->

<!-- TOAST -->
<div id="toast"></div>

<script>
// --------------------------------------
//  DATA LAYER (localStorage persistence)
// --------------------------------------
function loadAccounts() {
  return JSON.parse(localStorage.getItem('nex_accounts') || '[]');
}
function saveAccounts(arr) {
  localStorage.setItem('nex_accounts', JSON.stringify(arr));
}
function getAccount(accNo) {
  return loadAccounts().find(a => a.accNo === String(accNo));
}
function updateAccount(updated) {
  const arr = loadAccounts().map(a => a.accNo === updated.accNo ? updated : a);
  saveAccounts(arr);
}

// --------------------------------------
//  SESSION
// --------------------------------------
let currentAccNo = null;
let undoStack = [];
let pinBuffer = '';

function currentUser() {
  return currentAccNo ? getAccount(currentAccNo) : null;
}

// --------------------------------------
//  NAVIGATION
// --------------------------------------
function showPage(pageId, el) {
  document.querySelectorAll('.page').forEach(p => p.classList.remove('active'));
  document.querySelectorAll('.nav-item').forEach(n => n.classList.remove('active'));
  document.getElementById(pageId).classList.add('active');
  if (el) el.classList.add('active');

  // Refresh data on page switch
  if (pageId === 'dashPage') refreshDash();
  if (pageId === 'historyPage') renderHistory();
  if (pageId === 'adminPage') refreshAdmin();
  if (pageId === 'settingsPage') refreshSettings();
  if (pageId === 'transferPage') {
    const u = currentUser();
    if (u) document.getElementById('fromAcc').value = u.accNo + ' � ' + u.name;
  }
}

// --------------------------------------
//  KEYPAD (PIN entry)
// --------------------------------------
function kp(d) {
  if (pinBuffer.length >= 4) return;
  pinBuffer += String(d);
  updatePinDots();
}
function kpClear() { pinBuffer = ''; updatePinDots(); }
function updatePinDots() {
  for (let i = 0; i < 4; i++) {
    document.getElementById('pd' + i).classList.toggle('filled', i < pinBuffer.length);
  }
}

// --------------------------------------
//  CREATE ACCOUNT
// --------------------------------------
function createAccount() {
  const accNo = document.getElementById('accNo').value.trim();
  const name = document.getElementById('name').value.trim();
  const email = document.getElementById('email').value.trim();
  const pin = document.getElementById('pin').value.trim();
  const balance = parseFloat(document.getElementById('initBalance').value);
  const type = document.getElementById('accType').value;

  if (!accNo || !name || !pin || isNaN(balance)) return toast('Fill all required fields', 'error');
  if (pin.length !== 4) return toast('PIN must be exactly 4 digits', 'error');
  if (balance < 500) return toast('Minimum initial deposit is ?500', 'warn');
  if (getAccount(accNo)) return toast('Account number already exists', 'error');

  const accounts = loadAccounts();
  accounts.push({
    accNo: String(accNo), name, email, pin, balance,
    type, history: [], createdAt: new Date().toISOString()
  });
  saveAccounts(accounts);

  toast('Account created successfully! ?');
  ['accNo','name','email','pin','initBalance'].forEach(id => document.getElementById(id).value = '');
  refreshAdmin();
}

// --------------------------------------
//  LOGIN
// --------------------------------------
function loginAccount() {
  const accNo = document.getElementById('loginAccNo').value.trim();
  const pin = pinBuffer;
  const acc = loadAccounts().find(a => a.accNo === String(accNo) && a.pin === pin);

  if (!acc) { toast('Invalid account number or PIN', 'error'); kpClear(); return; }

  currentAccNo = acc.accNo;
  undoStack = [];

  // Unlock nav
  ['nav-dashboard','nav-transact','nav-transfer','nav-history','nav-settings','nav-logout']
    .forEach(id => document.getElementById(id).classList.remove('nav-locked'));

  document.getElementById('userBadge').textContent = acc.name.split(' ')[0];
  document.getElementById('userBadge').style.display = 'block';
  document.getElementById('onlineDot').style.display = 'block';

  toast(`Welcome back, ${acc.name.split(' ')[0]}! ??`);
  kpClear();
  document.getElementById('loginAccNo').value = '';
  showPage('dashPage', document.querySelector('[data-page="dashPage"]'));
}

// --------------------------------------
//  LOGOUT
// --------------------------------------
function logout() {
  if (!currentAccNo) return;
  currentAccNo = null;
  undoStack = [];

  ['nav-dashboard','nav-transact','nav-transfer','nav-history','nav-settings','nav-logout']
    .forEach(id => document.getElementById(id).classList.add('nav-locked'));

  document.getElementById('userBadge').style.display = 'none';
  document.getElementById('onlineDot').style.display = 'none';

  toast('Logged out successfully.');
  showPage('loginPage', document.querySelector('[data-page="loginPage"]'));
}

// --------------------------------------
//  DEPOSIT
// --------------------------------------
function deposit() {
  if (!currentAccNo) return;
  const amount = parseFloat(document.getElementById('txAmount').value);
  const note = document.getElementById('txNote').value.trim() || 'Deposit';
  if (isNaN(amount) || amount <= 0) return toast('Enter a valid amount', 'error');

  const acc = currentUser();
  undoStack.push({ balance: acc.balance, histLen: acc.history.length });
  acc.balance += amount;
  acc.history.push({ type: 'Deposit', amount, note, time: new Date().toISOString() });
  updateAccount(acc);

  toast(`?${fmt(amount)} deposited ?`);
  document.getElementById('txAmount').value = '';
  document.getElementById('txNote').value = '';
  refreshDash();
}

// --------------------------------------
//  WITHDRAW
// --------------------------------------
function withdraw() {
  if (!currentAccNo) return;
  const amount = parseFloat(document.getElementById('txAmount').value);
  const note = document.getElementById('txNote').value.trim() || 'Withdrawal';
  if (isNaN(amount) || amount <= 0) return toast('Enter a valid amount', 'error');

  const acc = currentUser();
  if (amount > acc.balance) return toast('Insufficient balance!', 'error');

  undoStack.push({ balance: acc.balance, histLen: acc.history.length });
  acc.balance -= amount;
  acc.history.push({ type: 'Withdraw', amount, note, time: new Date().toISOString() });
  updateAccount(acc);

  toast(`?${fmt(amount)} withdrawn ?`);
  document.getElementById('txAmount').value = '';
  document.getElementById('txNote').value = '';
  refreshDash();
}

// --------------------------------------
//  TRANSFER
// --------------------------------------
function transferFunds() {
  if (!currentAccNo) return;
  const toAccNo = document.getElementById('toAcc').value.trim();
  const amount = parseFloat(document.getElementById('trfAmount').value);
  const remark = document.getElementById('trfRemark').value.trim() || 'Transfer';

  if (!toAccNo || isNaN(amount) || amount <= 0) return toast('Fill all transfer fields', 'error');
  if (toAccNo === currentAccNo) return toast('Cannot transfer to same account', 'error');

  const sender = currentUser();
  const receiver = getAccount(toAccNo);
  if (!receiver) return toast('Recipient account not found', 'error');
  if (amount > sender.balance) return toast('Insufficient balance!', 'error');

  undoStack.push({ balance: sender.balance, histLen: sender.history.length });

  sender.balance -= amount;
  sender.history.push({ type: 'Transfer', amount, note: `To ${receiver.name} (${toAccNo}) � ${remark}`, time: new Date().toISOString() });

  receiver.balance += amount;
  receiver.history.push({ type: 'Deposit', amount, note: `From ${sender.name} (${sender.accNo}) � ${remark}`, time: new Date().toISOString() });

  updateAccount(sender);
  updateAccount(receiver);

  toast(`?${fmt(amount)} transferred to ${receiver.name} ?`);
  ['toAcc','trfAmount','trfRemark'].forEach(id => document.getElementById(id).value = '');
}

// --------------------------------------
//  UNDO
// --------------------------------------
function undoLast() {
  if (!currentAccNo) return;
  if (undoStack.length === 0) return toast('Nothing to undo', 'warn');

  const snap = undoStack.pop();
  const acc = currentUser();
  acc.balance = snap.balance;
  acc.history = acc.history.slice(0, snap.histLen);
  updateAccount(acc);

  toast('Last transaction undone ?', 'warn');
  refreshDash();
}

// --------------------------------------
//  CHANGE PIN
// --------------------------------------
function changePin() {
  if (!currentAccNo) return;
  const oldPin = document.getElementById('oldPin').value.trim();
  const newPin = document.getElementById('newPin').value.trim();
  const confPin = document.getElementById('confPin').value.trim();

  const acc = currentUser();
  if (acc.pin !== oldPin) return toast('Current PIN is incorrect', 'error');
  if (newPin.length !== 4) return toast('New PIN must be 4 digits', 'error');
  if (newPin !== confPin) return toast('PINs do not match', 'error');

  acc.pin = newPin;
  updateAccount(acc);
  toast('PIN updated successfully ?');
  ['oldPin','newPin','confPin'].forEach(id => document.getElementById(id).value = '');
}

// --------------------------------------
//  DELETE ACCOUNT
// --------------------------------------
function deleteAccount() {
  if (!currentAccNo) return;
  if (!confirm('Are you sure? This action is irreversible.')) return;

  const accounts = loadAccounts().filter(a => a.accNo !== currentAccNo);
  saveAccounts(accounts);
  toast('Account deleted.', 'warn');
  logout();
}

// --------------------------------------
//  QUICK AMOUNT
// --------------------------------------
function setAmt(v) {
  document.getElementById('txAmount').value = v;
}

// --------------------------------------
//  REFRESH DASHBOARD
// --------------------------------------
function refreshDash() {
  const acc = currentUser();
  if (!acc) return;

  const h = new Date().getHours();
  const g = h < 12 ? 'Good morning' : h < 18 ? 'Good afternoon' : 'Good evening';
  document.getElementById('dashGreet').textContent = `${g}, ${acc.name.split(' ')[0]}`;
  document.getElementById('dashSub').textContent = `// ${new Date().toLocaleDateString('en-IN', {weekday:'long', day:'numeric', month:'long'})}`;

  document.getElementById('dashBalance').textContent = '?' + fmt(acc.balance);
  document.getElementById('dashName').textContent = acc.name;
  document.getElementById('dashAcc').textContent = acc.accNo.padStart(12,'0').replace(/(.{4})/g,'$1 ').trim();

  const deps = acc.history.filter(t=>t.type==='Deposit').reduce((s,t)=>s+t.amount,0);
  const wits = acc.history.filter(t=>t.type==='Withdraw'||t.type==='Transfer').reduce((s,t)=>s+t.amount,0);

  document.getElementById('statDep').textContent = '?' + fmt(deps);
  document.getElementById('statWit').textContent = '?' + fmt(wits);
  document.getElementById('statTx').textContent = acc.history.length;

  // Recent 5
  const recent = [...acc.history].reverse().slice(0,5);
  const el = document.getElementById('recentTx');
  if (recent.length === 0) {
    el.innerHTML = `<div class="empty-state"><div class="es-icon">??</div><p>No transactions yet.</p></div>`;
    return;
  }
  el.innerHTML = recent.map(txHTML).join('');
}

// --------------------------------------
//  RENDER HISTORY
// --------------------------------------
function renderHistory() {
  const acc = currentUser();
  if (!acc) return;
  const filter = document.getElementById('histFilter').value;
  let list = [...acc.history].reverse();
  if (filter !== 'all') list = list.filter(t => t.type === filter);

  const el = document.getElementById('histList');
  if (list.length === 0) {
    el.innerHTML = `<div class="empty-state"><div class="es-icon">??</div><p>No matching transactions.</p></div>`;
    return;
  }
  el.innerHTML = list.map(txHTML).join('');
}

function txHTML(t) {
  const cls = t.type === 'Deposit' ? 'dep' : 'wit';
  const icon = t.type === 'Deposit' ? '?' : t.type === 'Transfer' ? '??' : '?';
  const sign = t.type === 'Deposit' ? '+' : '-';
  const timeStr = t.time ? new Date(t.time).toLocaleString('en-IN',{day:'numeric',month:'short',hour:'2-digit',minute:'2-digit'}) : '';
  return `
    <div class="tx-item">
      <div class="tx-left">
        <div class="tx-icon ${cls}">${icon}</div>
        <div class="tx-info">
          <div class="tx-type">${t.note || t.type} <span class="tx-badge ${cls}">${t.type}</span></div>
          <div class="tx-time">${timeStr}</div>
        </div>
      </div>
      <div class="tx-amount ${cls}">${sign}?${fmt(t.amount)}</div>
    </div>`;
}

// --------------------------------------
//  SETTINGS REFRESH
// --------------------------------------
function refreshSettings() {
  const acc = currentUser();
  if (!acc) return;
  document.getElementById('settingsInfo').innerHTML = `
    Account No: &nbsp;&nbsp;${acc.accNo}<br>
    Name: &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;${acc.name}<br>
    Email: &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;${acc.email || '�'}<br>
    Type: &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;${acc.type || 'Savings'}<br>
    Created: &nbsp;&nbsp;&nbsp;&nbsp;${acc.createdAt ? new Date(acc.createdAt).toLocaleDateString('en-IN') : '�'}
  `;
}

// --------------------------------------
//  ADMIN REFRESH
// --------------------------------------
function refreshAdmin() {
  const accounts = loadAccounts();
  document.getElementById('adminTotal').textContent = accounts.length;
  document.getElementById('adminFunds').textContent = '?' + fmt(accounts.reduce((s,a)=>s+a.balance,0));
  document.getElementById('adminTxCount').textContent = accounts.reduce((s,a)=>s+a.history.length,0);

  const tbody = document.getElementById('adminTable');
  if (accounts.length === 0) {
    tbody.innerHTML = `<tr><td colspan="6" style="text-align:center;color:var(--muted);padding:40px;">No accounts found.</td></tr>`;
    return;
  }
  tbody.innerHTML = accounts.map(a => `
    <tr>
      <td>${a.accNo}</td>
      <td>${a.name}</td>
      <td><span class="badge badge-purple">${a.type || 'savings'}</span></td>
      <td style="color:var(--accent);">?${fmt(a.balance)}</td>
      <td>${a.history.length}</td>
      <td><span class="badge badge-green">Active</span></td>
    </tr>
  `).join('');
}

// --------------------------------------
//  TOAST
// --------------------------------------
let toastTimer;
function toast(msg, type='') {
  const el = document.getElementById('toast');
  el.textContent = msg;
  el.className = type;
  el.style.display = 'block';
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => { el.style.display = 'none'; }, 3000);
}

// --------------------------------------
//  FORMAT NUMBER
// --------------------------------------
function fmt(n) {
  return Number(n).toLocaleString('en-IN', {minimumFractionDigits:2, maximumFractionDigits:2});
}

// --------------------------------------
//  INIT
// --------------------------------------
refreshAdmin();
</script>
</body>
</html>
