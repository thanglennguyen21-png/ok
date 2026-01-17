--// PASBETIN STYLE HITBOX (LEGIT / INVISIBLE)

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local LP = Players.LocalPlayer

-- SETTINGS
local ENABLED = false
local HITBOX_SIZE = 6
local MAX_DISTANCE = 35

-- GUI
local gui = Instance.new("ScreenGui")
pcall(function() gui.Parent = game.CoreGui end)

local btn = Instance.new("TextButton", gui)
btn.Size = UDim2.fromScale(0.15, 0.06)
btn.Position = UDim2.fromScale(0.42, 0.8)
btn.Text = "Hitbox: OFF"
btn.BackgroundColor3 = Color3.fromRGB(25,25,25)
btn.TextColor3 = Color3.new(1,1,1)
btn.BorderSizePixel = 0
btn.Active = true
btn.Draggable = true

btn.MouseButton1Click:Connect(function()
	ENABLED = not ENABLED
	btn.Text = ENABLED and "Hitbox: ON" or "Hitbox: OFF"
end)

-- MAIN LOOP
RunService.Heartbeat:Connect(function()
	if not ENABLED then return end
	if not LP.Character or not LP.Character:FindFirstChild("HumanoidRootPart") then return end

	local myHRP = LP.Character.HumanoidRootPart

	for _,plr in ipairs(Players:GetPlayers()) do
		if plr ~= LP and plr.Character then
			local hrp = plr.Character:FindFirstChild("HumanoidRootPart")
			local hum = plr.Character:FindFirstChild("Humanoid")

			if hrp and hum and hum.Health > 0 then
				if (hrp.Position - myHRP.Position).Magnitude <= MAX_DISTANCE then
					hrp.Size = Vector3.new(HITBOX_SIZE, HITBOX_SIZE, HITBOX_SIZE)
					hrp.Transparency = 1
					hrp.CanCollide = false
				end
			end
		end
	end
end)
